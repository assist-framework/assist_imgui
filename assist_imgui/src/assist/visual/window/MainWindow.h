#pragma once

#include <memory>
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <assist/core/model/Context.h>
#include <assist/visual/window/WindowBackend.h>
#include <assist/visual/widget/WidgetData.h>
#include <assist/core/helper/Scheduler.h>

namespace assist::visual {

class BaseCustomGUI;
class MainWindow;

class Backend : public core::InternalData {
public:

    typedef std::shared_ptr<Backend> SPtr;

    class WindowBackendCallback {
    public:
        virtual bool callback_backend(WindowBackend *) = 0;
    };

    Backend()
    : m_backend(NULL) {}

    inline WindowBackend * getBackend() { return m_backend; }

    inline void setBackend(WindowBackend * b) {
        m_backend = b;

        for (auto it=m_callback.cbegin();it!=m_callback.cend();it++)
            (*it)->callback_backend(m_backend);
    }

    inline void addWindowBackendCallback(WindowBackendCallback * l) { m_callback.insert(l); }

    inline std::pair<int,int> getWindowPos(MainWindow * mw) {
        if (m_backend) return m_backend->getWindowPos(mw);
        else return std::pair<int,int>();
    }

    inline std::pair<int,int> getWindowSize(MainWindow * mw) {
        if (m_backend) return m_backend->getWindowSize(mw);
        else return std::pair<int,int>();
    }

    inline std::string getWindowName(MainWindow * mw) {
        if (m_backend) return m_backend->getWindowName(mw);
        else return std::string();
    }

    inline double getFrequency(MainWindow * mw) {
        if (m_backend) return m_backend->getFrequency(mw);
        else return 0.0;
    }

    inline void setWindowPos(MainWindow * mw, std::pair<int,int> & pos) {
        if (m_backend) return m_backend->setWindowPos(mw,pos);
    }

    inline void setWindowSize(MainWindow * mw, std::pair<int,int> & size) {
        if (m_backend) return m_backend->setWindowSize(mw,size);
    }

    inline void setWindowName(MainWindow * mw, const std::string & name) {
        if (m_backend) return m_backend->setWindowName(mw,name);
    }

    inline void setFrequency(MainWindow * mw, double f) {
        if (m_backend) return m_backend->setFrequency(mw,f);
    }

    inline bool createWindow(const char * name, MainWindow * mw,double f) {
        if (m_backend) {
            // assist::core::helper::Scheduler::executeLater([this,name,mw,f]() {
                if (! m_backend->createWindow(name,mw,f)) {
                    std::cerr << "Cannot create window" << std::endl;
                    return false;
                }
            // });

            return true;
        }

        return false;
    }

    inline void beginWindow(MainWindow * m) {
        if (m_backend) m_backend->beginWindow(m);
    }

    inline void endWindow() {
        if (m_backend) m_backend->endWindow();
    }

    inline MainWindow * getWindow(const std::string & name) {
        if (m_backend) return m_backend->getWindow(name);
        return NULL;
    }

    inline MainWindow * getWindow(size_t id) {
        if (m_backend) return m_backend->getWindow(id);
        return NULL;
    }

    inline void getMainWindows(std::vector<MainWindow *> & mw) {
        if (m_backend) m_backend->getMainWindows(mw);
    }

    inline MainWindow * getActiveWindow() {
        if (m_backend) return m_backend->getActiveWindow();
        return NULL;
    }

protected:
    WindowBackend * m_backend;
    std::set<WindowBackendCallback *> m_callback;
};


class MainWindow {
public:

    template<class WINDOW, class... Vargs>
    static WINDOW * create(const char * name, double freq, unsigned x, unsigned y, unsigned w, unsigned h, Vargs... args) {
        WINDOW * mw = new WINDOW(args...);

        if (! mw->getBackend()->createWindow(name, mw,freq)) {
            delete mw;
            return NULL;
        }

        mw->setPos(x,y);
        mw->setSize(w,h);

        return mw;
    }

    template<class WINDOW, class... Vargs>
    static WINDOW * create(const char * name, double freq, unsigned w, unsigned h, Vargs... args) {
        WINDOW * mw = new WINDOW(args...);

        if (! mw->getBackend()->createWindow(name, mw, freq)) {
            delete mw;
            return NULL;
        }

        mw->setSize(w,h);

        return mw;
    }

    template<class WINDOW, class... Vargs>
    static WINDOW * create(const char * name, double freq, Vargs... args) {
        WINDOW * mw = new WINDOW(args...);

        if (! mw->getBackend()->createWindow(name, mw,freq)) {
            delete mw;
            return NULL;
        }

        return mw;
    }

    MainWindow()
    : m_want_to_close(false) {
        m_id = reinterpret_cast<std::uintptr_t>(this);
    }

    virtual ~MainWindow() {
        if (!m_want_to_close) {
            std::cerr << "ERROR DELETING WHILE STILL IN SCHEDULER" << std::endl;
        }
    }

    virtual bool init() = 0;

    virtual void createContext() = 0;

    virtual void setContext() = 0;

    virtual void addPopupWidget(std::function<bool()> w,const std::string & name) = 0;

    const std::string getName() {
        return getBackend()->getWindowName(this);
    }

    void setName(const std::string & name) {
        getBackend()->setWindowName(this,name);

        auto data = assist::core::helper::Scheduler::getSchedulingData(this);
        data->m_name = name;
    }

    size_t getId() { return m_id; }

    void setId(size_t s) { m_id = s; }

    std::pair<int,int> getPos() { return getBackend()->getWindowPos(this); }

    std::pair<int,int> getSize() { return getBackend()->getWindowSize(this); }

    double getFrequency() { return getBackend()->getFrequency(this); }

    void setPos(std::pair<int,int> pos) { getBackend()->setWindowPos(this, pos); }

    void setSize(std::pair<int,int> size) { getBackend()->setWindowSize(this, size); }

    void setFrequency(double f) { getBackend()->setFrequency(this,f); }

    // User zoom is a window-local multiplier, independent of the monitor DPI.
    // The backend applies it at a frame boundary, never while drawing widgets.
    float getUiScale() const { return m_uiScale; }
    void setUiScale(float value) {
        if (std::isfinite(value)) m_uiScale = std::clamp(value, 0.5f, 3.0f);
    }

    // Screenshot requests are consumed at the next complete render frame.
    int getScreenshotWidth() const { return m_screenshotWidth; }
    void setScreenshotWidth(int width) { m_screenshotWidth = width <= 0 ? 0 : std::clamp(width, 320, 8192); }
    void requestScreenshot(const std::string& path) { m_screenshotPath = path; }
    bool screenshotPending() const { return !m_screenshotPath.empty(); }
    std::string takeScreenshotPath() { std::string path; path.swap(m_screenshotPath); return path; }
    void setScreenshotStatus(const std::string& status) { m_screenshotStatus = status; }
    const std::string& screenshotStatus() const { return m_screenshotStatus; }

    // Capture can increase pixel density during UI construction without
    // changing the native window projection or its logical layout.
    void setNativeFramebufferScale(float x, float y) { m_nativeFramebufferScale = {x, y}; }
    std::pair<float,float> nativeFramebufferScale() const { return m_nativeFramebufferScale; }

    virtual void selectTab(const std::string&) {}

    // ImGui windows may expose several custom views either as tabs or as
    // recursively resizable panes. Other window backends keep the default
    // no-op implementation and therefore do not expose the toolbar buttons.
    virtual bool supportsViewSplit() const { return false; }
    virtual bool viewSplitEnabled() const { return false; }
    virtual void setViewSplitEnabled(bool) {}
    virtual void toggleViewSplit() {}
    virtual std::string viewSplitLayout() const { return {}; }
    virtual void setViewSplitLayout(const std::string&) {}
    virtual std::string viewSplitPanes() const { return {}; }
    virtual void setViewSplitPanes(const std::string&) {}
    virtual std::size_t viewPaneCount() const { return 1; }
    virtual std::string viewPaneName(std::size_t) const { return {}; }
    // An empty name selects MainContext without deleting the previous GUI.
    virtual void selectViewPane(std::size_t, const std::string&) {}
    virtual std::size_t activeViewPane() const { return 0; }
    virtual void splitViewPane(std::size_t, bool /*sideBySide*/) {}
    virtual void removeViewPane(std::size_t) {}
    virtual void previewViewSplit(std::size_t, bool /*sideBySide*/) {}

    void close_window() { m_want_to_close = true; }

    const std::type_info& getTypeInfo() const { return typeid(*this); }

    bool want_to_close() const  { return m_want_to_close; }

    void draw_window();

    static Backend * getBackend();

    static MainWindow * getActiveWindow();

protected:
    bool m_want_to_close;
    size_t m_id;
    float m_uiScale = 1.0f;
    int m_screenshotWidth = 3840;
    std::string m_screenshotPath, m_screenshotStatus;
    std::pair<float,float> m_nativeFramebufferScale{0.0f, 0.0f};

    virtual void draw_begin() = 0;

    virtual void draw_content() = 0;

    virtual void draw_end() = 0;


};

}
