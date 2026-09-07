#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include <GL/glext.h>
#include <assist/visual/window/VideoRecorder.h>
#include <imgui.h>
#include "Mp4Encoder.h"

#include <chrono>
#include <filesystem>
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
    bool recording() const override { return m_window != nullptr; }
    bool records(const MainWindow* window) const override { return window && m_window == window; }
    const std::string& status() const override { return m_status; }

    void start(MainWindow* window, const std::string& scene, int fps, int quality) override {
        if (recording()) return;
        try {
            if (!window) throw std::runtime_error("No active ImGui window");
            m_path.clear();
            m_path = reservePath(scene);
            m_fps = fps;
            m_quality = quality;
            m_window = window;
            m_lastPts = -1;
            m_status = "Recording: " + m_path;
        } catch (const std::exception& e) { fail(e.what()); }
    }

    void stop() override {
        if (!recording()) return;
        m_window = nullptr;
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
        m_pixels.clear();
    }

    void capture(MainWindow* window) override {
        if (!records(window)) return;
        try {
            const auto* draw = ImGui::GetDrawData();
            if (!draw) return;
            const int width = int(draw->DisplaySize.x * draw->FramebufferScale.x);
            const int height = int(draw->DisplaySize.y * draw->FramebufferScale.y);
            if (width <= 0 || height <= 0) return; // Minimized.
            if (!m_encoder.opened()) {
                m_encoder.open(m_path, width, height, m_fps, m_quality);
                m_width = width;
                m_height = height;
                m_pixels.resize(size_t(width) * size_t(height) * 4);
                m_start = Clock::now();
            } else if (width != m_width || height != m_height) {
                stop();
                m_status += " (stopped because the window was resized)";
                return;
            }
            const auto elapsed = std::chrono::duration<double>(Clock::now() - m_start).count();
            const int64_t pts = static_cast<int64_t>(elapsed * m_fps);
            if (pts <= m_lastPts) return;
            {
                ReadbackState state;
                glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, m_pixels.data());
                if (glGetError() != GL_NO_ERROR) throw std::runtime_error("OpenGL framebuffer read failed");
            }
            m_encoder.write(m_pixels.data(), pts);
            m_lastPts = pts;
        } catch (const std::exception& e) {
            const std::string error = e.what();
            stop();
            fail(error);
        }
    }
private:
    using Clock = std::chrono::steady_clock;
    void fail(const std::string& error) {
        m_status = "Video recording error: " + error;
        std::cerr << m_status << std::endl;
    }
    MainWindow* m_window = nullptr;
    Mp4Encoder m_encoder;
    std::vector<uint8_t> m_pixels;
    std::string m_path, m_status;
    int m_width = 0, m_height = 0, m_fps = 30, m_quality = 23;
    int64_t m_lastPts = -1;
    Clock::time_point m_start;
};

static void initPlugin() __attribute__((constructor));
static void initPlugin() {
    VideoRecorder::instance() = std::make_shared<Recorder>();
}
}
}
