#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include <GL/glext.h>
#include <assist/visual/window/VideoRecorder.h>
#include <imgui.h>
#include "Mp4Encoder.h"

extern "C" {
#include <libswscale/swscale.h>
}

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <memory>
#include <vector>
#include <iostream>
#include <stdexcept>
#include <system_error>
#include <fcntl.h>
#include <unistd.h>

namespace assist::visual::ffmpeg {
namespace {
// Reserve a unique filename atomically; never overwrite an existing recording.
std::string reservePath(const std::string& scene) {
    if (scene.empty()) throw std::runtime_error("Save or load a scene before recording");
    const auto path = std::filesystem::absolute(scene);
    if (!std::filesystem::is_regular_file(path)) throw std::runtime_error("Scene file does not exist: " + scene);
    for (unsigned i = 1; i < 1000000; ++i) {
        auto output = path.parent_path() / (path.stem().string() + "_recording_" + std::to_string(i) + ".mp4");
        const int fd = ::open(output.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0666);
        if (fd >= 0) { ::close(fd); return output.string(); }
        if (errno != EEXIST) throw std::system_error(errno, std::generic_category(), "Create recording");
    }
    throw std::runtime_error("No free recording filename");
}

// Preserve all state that affects a CPU pixel read, including another plugin's PBO.
class ReadbackState {
public:
    ReadbackState() {
        glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &framebuffer);
        glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING, &buffer);
        glGetIntegerv(GL_PACK_ALIGNMENT, &alignment);
        glGetIntegerv(GL_PACK_ROW_LENGTH, &rowLength);
        glGetIntegerv(GL_PACK_SKIP_ROWS, &skipRows);
        glGetIntegerv(GL_PACK_SKIP_PIXELS, &skipPixels);
        glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
        glGetIntegerv(GL_READ_BUFFER, &readBuffer);
        GLboolean doubleBuffered = GL_FALSE;
        glGetBooleanv(GL_DOUBLEBUFFER, &doubleBuffered);
        glReadBuffer(doubleBuffered ? GL_BACK : GL_FRONT);
        glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glPixelStorei(GL_PACK_ROW_LENGTH, 0);
        glPixelStorei(GL_PACK_SKIP_ROWS, 0);
        glPixelStorei(GL_PACK_SKIP_PIXELS, 0);
    }
    ~ReadbackState() {
        glReadBuffer(readBuffer);
        glBindFramebuffer(GL_READ_FRAMEBUFFER, framebuffer);
        glBindBuffer(GL_PIXEL_PACK_BUFFER, buffer);
        glPixelStorei(GL_PACK_ALIGNMENT, alignment);
        glPixelStorei(GL_PACK_ROW_LENGTH, rowLength);
        glPixelStorei(GL_PACK_SKIP_ROWS, skipRows);
        glPixelStorei(GL_PACK_SKIP_PIXELS, skipPixels);
    }
private:
    GLint framebuffer, buffer, readBuffer, alignment, rowLength, skipRows, skipPixels;
};

class Recorder final : public VideoRecorder {
public:
    ~Recorder() override { stop(); }
    bool recording() const override { return !m_windows.empty(); }
    bool records(const MainWindow* window) const override {
        return std::any_of(m_windows.begin(), m_windows.end(), [window](const WindowFrame& frame) {
            return frame.window == window;
        });
    }
    const std::string& status() const override { return m_status; }

    void start(const std::vector<MainWindow*>& windows, const std::string& scene, int fps, int quality) override {
        if (recording()) return;
        try {
            std::vector<WindowFrame> frames;
            for (auto* window : windows) {
                if (window && std::none_of(frames.begin(), frames.end(), [window](const WindowFrame& frame) {
                    return frame.window == window;
                })) frames.emplace_back(window);
            }
            if (frames.empty()) throw std::runtime_error("No active ImGui window");
            if (fps < 1 || fps > 120 || quality < 0 || quality > 51)
                throw std::runtime_error("Invalid recording frame rate or quality");

            m_path.clear();
            m_path = reservePath(scene);
            m_fps = fps;
            m_quality = quality;
            m_windows = std::move(frames);
            m_captureStart = Clock::now();
            m_lastPts = -1;
            m_status = "Waiting for the first frame from each selected window";
        } catch (const std::exception& e) { fail(e.what()); }
    }

    void stop() override {
        if (!recording()) return;
        m_windows.clear();
        try {
            const bool hasFrames = m_encoder.opened() && m_lastPts >= 0;
            m_encoder.finish();
            if (hasFrames) m_status = "Saved: " + m_path;
            else {
                std::error_code ignored;
                std::filesystem::remove(m_path, ignored);
                m_status = "Recording cancelled (no frames)";
            }
        } catch (const std::exception& e) { fail(e.what()); }
        m_mosaic.clear();
    }

    void capture(MainWindow* window) override {
        auto it = std::find_if(m_windows.begin(), m_windows.end(), [window](const WindowFrame& frame) {
            return frame.window == window;
        });
        if (it == m_windows.end()) return;
        auto& frame = *it;
        try {
            const auto* draw = ImGui::GetDrawData();
            if (!draw) return;
            const int width = int(draw->DisplaySize.x * draw->FramebufferScale.x);
            const int height = int(draw->DisplaySize.y * draw->FramebufferScale.y);
            if (width <= 0 || height <= 0) return; // Minimized.
            if (!frame.pixels.empty() && (width != frame.width || height != frame.height)) {
                stop();
                m_status += " (stopped because the window was resized)";
                return;
            }

            const auto now = Clock::now();
            const auto tick = frameTick(now - m_captureStart);
            if (tick > frame.lastCapture) {
                if (frame.pixels.empty()) {
                    if (width > maxVideoExtent || height > maxVideoExtent)
                        throw std::runtime_error("Recording window exceeds the encoder dimensions");
                    frame.width = width;
                    frame.height = height;
                    frame.pixels.resize(size_t(width) * size_t(height) * 4 + scalePadding);
                }
                ReadbackState state;
                glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, frame.pixels.data());
                if (glGetError() != GL_NO_ERROR) throw std::runtime_error("OpenGL framebuffer read failed");
                frame.lastCapture = tick;
            }

            if (!m_encoder.opened()) {
                if (std::any_of(m_windows.begin(), m_windows.end(), [](const WindowFrame& source) {
                    return source.pixels.empty();
                })) return;
                openEncoder(tick);
            }

            const int64_t pts = tick - m_firstTick;
            if (pts <= m_lastPts) return;
            m_encoder.write(composite(), pts);
            m_lastPts = pts;
        } catch (const std::exception& e) {
            const std::string error = e.what();
            stop();
            fail(error);
        }
    }
private:
    using Clock = std::chrono::steady_clock;
    static constexpr int maxVideoExtent = 16384;
    static constexpr int scalePadding = 64;

    struct WindowFrame {
        explicit WindowFrame(MainWindow* source) : window(source) {}

        double aspect() const { return static_cast<double>(width) / height; }
        double area() const { return static_cast<double>(width) * height; }

        MainWindow* window;
        int width = 0, height = 0;
        int x = 0, y = 0;
        int tileWidth = 0, tileHeight = 0, scaledStride = 0;
        int64_t lastCapture = -1;
        int64_t lastScaled = -1;
        std::vector<uint8_t> pixels;
        std::vector<uint8_t> scaledPixels;
        std::unique_ptr<SwsContext, decltype(&sws_freeContext)> scaler{nullptr, sws_freeContext};
    };

    struct Tile {
        double x, y, right, bottom;
    };

    int64_t frameTick(Clock::duration elapsed) const {
        return static_cast<int64_t>(std::chrono::duration<double>(elapsed).count() * m_fps);
    }

    void arrangeWindows() {
        const auto count = m_windows.size();
        const auto largest = static_cast<size_t>(std::max_element(m_windows.begin(), m_windows.end(),
            [](const WindowFrame& a, const WindowFrame& b) { return a.area() < b.area(); }) - m_windows.begin());
        std::vector<Tile> tiles(count);
        double width = 1.0, height = 1.0;
        double scale = m_windows[largest].height;
        if (count == 2) {
            const double split = m_windows[0].aspect();
            width = split + m_windows[1].aspect();
            tiles[0] = {0, 0, split, height};
            tiles[1] = {split, 0, width, height};
        } else if (count == 3) {
            // Keep the main window large and join the side windows at equal width.
            const auto top = largest == 0 ? 1 : 0;
            const auto bottom = largest == 2 ? 1 : 2;
            const double mainWidth = m_windows[largest].aspect();
            const double sideWidth = 1.0 / (1.0 / m_windows[top].aspect() + 1.0 / m_windows[bottom].aspect());
            const double split = sideWidth / m_windows[top].aspect();
            width = mainWidth + sideWidth;
            tiles[largest] = {0, 0, mainWidth, height};
            tiles[top] = {mainWidth, 0, width, split};
            tiles[bottom] = {mainWidth, split, width, height};
        } else {
            // Justify each row to the same width and avoid a nearly empty last row.
            const auto rows = static_cast<size_t>(std::lround(std::sqrt(static_cast<double>(count))));
            double totalArea = 0.0;
            height = 0.0;
            for (size_t row = 0, first = 0; row < rows; ++row) {
                const auto end = first + count / rows + (row < count % rows ? 1 : 0);
                double aspects = 0.0;
                for (size_t i = first; i < end; ++i) {
                    aspects += m_windows[i].aspect();
                    totalArea += m_windows[i].area();
                }
                const double rowHeight = width / aspects;
                double x = 0.0;
                for (size_t i = first; i < end; ++i) {
                    const double right = i + 1 == end ? width : x + m_windows[i].aspect() * rowHeight;
                    tiles[i] = {x, height, right, height + rowHeight};
                    x = right;
                }
                height += rowHeight;
                first = end;
            }
            scale = std::sqrt(totalArea / (width * height));
        }

        scale = std::min(scale, maxVideoExtent / std::max(width, height));
        // Align seams to the encoder's 2x2 chroma blocks when every tile can fit one.
        const bool alignChroma = std::all_of(tiles.begin(), tiles.end(), [scale](const Tile& tile) {
            return (tile.right - tile.x) * scale >= 2.0 && (tile.bottom - tile.y) * scale >= 2.0;
        });
        const int quantum = alignChroma ? 2 : 1;
        const auto pixel = [scale, quantum](double edge) {
            return quantum * static_cast<int>(std::lround(edge * scale / quantum));
        };
        m_width = pixel(width);
        m_height = pixel(height);
        for (size_t i = 0; i < count; ++i) {
            auto& frame = m_windows[i];
            const auto& tile = tiles[i];
            frame.x = pixel(tile.x);
            frame.y = pixel(tile.y);
            frame.tileWidth = pixel(tile.right) - frame.x;
            frame.tileHeight = pixel(tile.bottom) - frame.y;
            if (frame.tileWidth < 1 || frame.tileHeight < 1)
                throw std::runtime_error("A recording tile is too small for the mosaic");
        }
    }

    void openEncoder(int64_t tick) {
        if (m_windows.size() == 1) {
            m_width = m_windows.front().width;
            m_height = m_windows.front().height;
        } else {
            arrangeWindows();
            m_mosaic.assign(size_t(m_width) * size_t(m_height) * 4 + scalePadding, 0);
        }
        m_encoder.open(m_path, m_width, m_height, m_fps, m_quality);
        m_firstTick = tick;
        m_status = "Recording: " + m_path;
    }

    const uint8_t* composite() {
        if (m_windows.size() == 1) return m_windows.front().pixels.data();
        // Source and encoder rows both run bottom-up; grid offsets run from the top.
        const size_t stride = size_t(m_width) * 4;
        for (auto& frame : m_windows) {
            const size_t rowBytes = size_t(frame.tileWidth) * 4;
            const size_t bottom = size_t(m_height - frame.y - frame.tileHeight);
            const bool rescale = frame.width != frame.tileWidth || frame.height != frame.tileHeight;
            if (rescale && frame.lastScaled != frame.lastCapture)
                scaleFrame(frame);
            const auto& pixels = rescale ? frame.scaledPixels : frame.pixels;
            const size_t sourceStride = rescale ? size_t(frame.scaledStride) : rowBytes;
            for (int row = 0; row < frame.tileHeight; ++row) {
                auto* target = m_mosaic.data() + (bottom + size_t(row)) * stride + size_t(frame.x) * 4;
                std::memcpy(target, pixels.data() + size_t(row) * sourceStride, rowBytes);
            }
        }
        return m_mosaic.data();
    }

    static void scaleFrame(WindowFrame& frame) {
        if (!frame.scaler) {
            frame.scaler.reset(sws_getContext(frame.width, frame.height, AV_PIX_FMT_RGBA,
                frame.tileWidth, frame.tileHeight, AV_PIX_FMT_RGBA, SWS_BILINEAR, nullptr, nullptr, nullptr));
            if (!frame.scaler)
                throw std::runtime_error("Cannot resize a window for the recording mosaic");
            frame.scaledStride = (frame.tileWidth * 4 + scalePadding - 1) & ~(scalePadding - 1);
            frame.scaledPixels.resize(size_t(frame.scaledStride) * size_t(frame.tileHeight) + scalePadding);
        }
        const uint8_t* source[] = {frame.pixels.data(), nullptr, nullptr, nullptr};
        const int sourceStride[] = {frame.width * 4, 0, 0, 0};
        uint8_t* target[] = {frame.scaledPixels.data(), nullptr, nullptr, nullptr};
        const int targetStride[] = {frame.scaledStride, 0, 0, 0};
        if (sws_scale(frame.scaler.get(), source, sourceStride, 0, frame.height, target, targetStride) != frame.tileHeight)
            throw std::runtime_error("Incomplete window resize for the recording mosaic");
        frame.lastScaled = frame.lastCapture;
    }

    void fail(const std::string& error) {
        m_status = "Video recording error: " + error;
        std::cerr << m_status << std::endl;
    }
    std::vector<WindowFrame> m_windows;
    Mp4Encoder m_encoder;
    std::vector<uint8_t> m_mosaic;
    std::string m_path, m_status;
    int m_width = 0, m_height = 0, m_fps = 30, m_quality = 23;
    int64_t m_firstTick = 0;
    int64_t m_lastPts = -1;
    Clock::time_point m_captureStart;
};

static void initPlugin() __attribute__((constructor));
static void initPlugin() {
    VideoRecorder::instance() = std::make_shared<Recorder>();
}
}
}
