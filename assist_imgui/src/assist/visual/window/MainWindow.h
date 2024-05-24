#pragma once

#include <memory>
#include <assist/core/Context.h>
#include <assist/visual/window/WindowBackend.h>
#include <assist/visual/widget/WidgetData.h>

namespace assist::visual {

class BaseCustomGUI;


class MainWindow {
public:

    class WindowBackendCallback {
    public:
        virtual bool callback_backend(WindowBackend *) = 0;
    };

    template<class WINDOW, class... Vargs>
    static WINDOW * create(const char * name, double freq, unsigned x, unsigned y, unsigned w, unsigned h, Vargs... args) {
        WINDOW * mw = new WINDOW(args...);

        if (! getBackend()->createWindow(name, mw,freq)) {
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

        if (! getBackend()->createWindow(name, mw, freq)) {
            delete mw;
            return NULL;
        }

        mw->setSize(w,h);

        return mw;
    }

    template<class WINDOW, class... Vargs>
    static WINDOW * create(const char * name, double freq, Vargs... args) {
        WINDOW * mw = new WINDOW(args...);

        if (! getBackend()->createWindow(name, mw,freq)) {
            delete mw;
            return NULL;
        }

        return mw;
    }

    MainWindow()
    : m_want_to_close(false)
    {}

    virtual ~MainWindow() {
        if (!m_want_to_close) {
            std::cerr << "ERROR DELETING WHILE STILL IN SCHEDULER" << std::endl;
        }
    }

    void draw_window();

    virtual bool init() = 0;

    virtual void setContext() = 0;

    virtual void addPopupWidget(visual::BaseWidgetData::SPtr w) = 0;

    const std::string getName() {
        return getBackend()->getWindowName(this);
    }

    void setName(const std::string & name) {
        getBackend()->setWindowName(this,name);

        auto data = assist::core::helper::Scheduler::getSchedulingData(this);
        data->m_name = name;
    }

    std::pair<int,int> getPos() { return getBackend()->getWindowPos(this); }

    std::pair<int,int> getSize() { return getBackend()->getWindowSize(this); }

    double getFrequency() { return getBackend()->getFrequency(this); }

    void setPos(std::pair<int,int> pos) { getBackend()->setWindowPos(this, pos); }

    void setSize(std::pair<int,int> size) { getBackend()->setWindowSize(this, size); }

    void setFrequency(double f) { getBackend()->setFrequency(this,f); }

    void close_window() { m_want_to_close = true; }

    const std::type_info& getTypeInfo() const { return typeid(*this); }

    bool want_to_close() const  { return m_want_to_close; }

    static WindowBackend * getBackend();

    static void setBackend(WindowBackend * b);

    static void setWindowBackendCallback(WindowBackendCallback * l);

    static MainWindow * getActiveWindow();

protected:
    bool m_want_to_close;

    virtual void draw_begin() = 0;

    virtual void draw_content() = 0;

    virtual void draw_end() = 0;

};

}

