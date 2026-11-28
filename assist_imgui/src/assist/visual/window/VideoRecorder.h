#pragma once

#include <memory>
#include <string>
#include <cstdint>
#include <vector>

namespace assist::visual {
class MainWindow;

// Implemented by an optional recording plugin. All calls run on the GUI thread.
class VideoRecorder {
public:
    virtual ~VideoRecorder() = default;
    virtual void start(const std::vector<MainWindow*>& windows, const std::string& scene,
                       int fps, int quality, int outputWidth = 0) = 0;
    virtual void stop() = 0;
    // Native backend owns the offscreen rendering and pixel readback.
    // Pixels are bottom-up RGBA and remain valid for this synchronous call.
    virtual int outputWidth() const = 0;
    virtual bool wantsFrame(const MainWindow* window) const = 0;
    virtual void capture(MainWindow* window, const uint8_t* pixels, int width, int height) = 0;
    virtual void captureFailed(const std::string& reason) = 0;
    virtual bool recording() const = 0;
    virtual bool records(const MainWindow* window) const = 0;
    virtual const std::string& status() const = 0;

    // Out-of-line storage shared by assist_imgui and dynamically loaded plugins.
    static std::shared_ptr<VideoRecorder>& instance();
};
}
