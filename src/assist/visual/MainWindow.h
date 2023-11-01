#pragma once

#include <memory>
#include <assist/core/Context.h>
#include <assist/visual/WindowBackend.h>

namespace assist::visual {

class BaseCustomGUI;

class MainWindow {
public:
    template<class WINDOW, class... Vargs>
    static WINDOW * create(const char * name, bool closeOnQuit, double freq, unsigned x, unsigned y, unsigned w, unsigned h, Vargs... args) {
        WINDOW * mw = new WINDOW(name, closeOnQuit, args...);

        if (! getBackend()->createWindow(mw,freq)) {
            delete mw;
            return NULL;
        }

        mw->setPos(x,y);
        mw->setSize(w,h);

        return mw;
    }

    template<class WINDOW, class... Vargs>
    static WINDOW * create(const char * name, bool closeOnQuit, double freq, unsigned w, unsigned h, Vargs... args) {
        WINDOW * mw = new WINDOW(name, closeOnQuit, args...);

        if (! getBackend()->createWindow(mw,freq)) {
            delete mw;
            return NULL;
        }

        mw->setSize(w,h);

        return mw;
    }

    template<class WINDOW, class... Vargs>
    static WINDOW * create(const char * name, bool closeOnQuit, double freq, Vargs... args) {
        WINDOW * mw = new WINDOW(name, closeOnQuit, args...);

        if (! getBackend()->createWindow(mw,freq)) {
            delete mw;
            return NULL;
        }

        return mw;
    }

    MainWindow(const char * n, bool c)
    : m_name(n)
    , m_closeOnQuit(c)
    , m_want_to_close(false)
    {}

//    core::InternalDataContainer & internalData() override {
//        return m_internalData;
//    }

    virtual ~MainWindow() {
        if (!m_want_to_close) {
            std::cerr << "ERROR DELETING WHILE STILL IN SCHEDULER" << std::endl;
        }

        if (m_closeOnQuit)
            getBackend()->closeApplication();
    }

    virtual void draw() = 0;

    virtual bool init() = 0;

    virtual void setContext() = 0;

    virtual void remove_custom_gui(BaseCustomGUI * ) = 0;

    virtual void add_custom_gui(BaseCustomGUI * ) = 0;

    virtual void getMainWindows(std::vector<MainWindow*> & windows) = 0;

    inline const std::string & getName() { return m_name; }

    void setName(const std::string & name) {
        m_name = name;
        getBackend()->setWindowName(this,m_name);
    }

    std::pair<int,int> getPos() { return getBackend()->getWindowPos(this); }

    std::pair<int,int> getSize() { return getBackend()->getWindowSize(this); }

    double getFrequency() { return getBackend()->getFrequency(this); }

    void setPos(std::pair<int,int> pos) { getBackend()->setWindowPos(this, pos); }

    void setSize(std::pair<int,int> size) { getBackend()->setWindowSize(this, size); }

    void setFrequency(double f) { getBackend()->setFrequency(this,f); }

    void close_window() { m_want_to_close = true; }

    const std::type_info& getTypeInfo() const {
        return typeid(*this);
    }

    bool want_to_close() const  { return m_want_to_close; }

    bool getCloseOnQuit() const  { return m_closeOnQuit; }

    void setCloseOnQuit(bool b) { m_closeOnQuit = b; }

    static WindowBackend * getBackend();

    static void setBackend(WindowBackend * b);

protected:

    std::string m_name;
    bool m_closeOnQuit;
    bool m_want_to_close;
};

}

