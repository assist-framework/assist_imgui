#pragma once

#include <memory>
#include <string>
#include <vector>

namespace assist::visual {
class MainWindow;

// Implemented by an optional recording plugin. All calls run on the GUI thread.
class VideoRecorder {
public:
    virtual ~VideoRecorder() = default;
    virtual void start(const std::vector<MainWindow*>& windows, const std::string& scene, int fps, int quality) = 0;
    virtual void stop() = 0;
    virtual void capture(MainWindow* window) = 0;
    virtual bool recording() const = 0;
    virtual bool records(const MainWindow* window) const = 0;
    virtual const std::string& status() const = 0;

    // Out-of-line storage shared by assist_imgui and dynamically loaded plugins.
    static std::shared_ptr<VideoRecorder>& instance();
};
}
