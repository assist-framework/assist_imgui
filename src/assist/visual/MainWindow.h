#pragma once

#include <memory>
#include <assist/core/Context.h>
#include <assist/visual/WindowBackend.h>

namespace assist::visual {

class BaseCustomGUI;

class MainWindow {
public:
    template<class WINDOW, class... Vargs>
    static WINDOW * create(WindowBackend * backend, const char * name, bool closeOnQuit, double freq, unsigned x, unsigned y, unsigned w, unsigned h, Vargs... args) {
        WINDOW * mw = new WINDOW(backend, name, closeOnQuit, args...);

        if (! backend->createWindow(mw,freq)) {
            delete mw;
            return NULL;
        }

        mw->setPos(x,y);
        mw->setSize(w,h);

        return mw;
    }

    template<class WINDOW, class... Vargs>
    static WINDOW * create(WindowBackend * backend, const char * name, bool closeOnQuit, double freq, unsigned w, unsigned h, Vargs... args) {
        WINDOW * mw = new WINDOW(backend, name, closeOnQuit, args...);

        if (! backend->createWindow(mw,freq)) {
            delete mw;
            return NULL;
        }

        mw->setSize(w,h);

        return mw;
    }

    template<class WINDOW, class... Vargs>
    static WINDOW * create(WindowBackend * backend, const char * name, bool closeOnQuit, double freq, Vargs... args) {
        WINDOW * mw = new WINDOW(backend, name, closeOnQuit, args...);

        if (! backend->createWindow(mw,freq)) {
            delete mw;
            return NULL;
        }

        return mw;
    }

    MainWindow(WindowBackend * b, const char * n, bool c)
    : m_backend(b)
    , m_name(n)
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
            m_backend->closeApplication();
    }

    virtual void draw() = 0;

    virtual bool init() = 0;

    virtual void setContext() = 0;

    virtual void remove_custom_gui(BaseCustomGUI * ) = 0;

    virtual void add_custom_gui(BaseCustomGUI * ) = 0;

    inline const std::string & getName() { return m_name; }

    void setName(const std::string & name) {
        m_name = name;
        m_backend->setWindowName(this,m_name);
    }

    std::pair<int,int> getPos() { return m_backend->getWindowPos(this); }

    std::pair<int,int> getSize() { return m_backend->getWindowSize(this); }

    double getFrequency() { return m_backend->getFrequency(this); }

    void setPos(std::pair<int,int> pos) { m_backend->setWindowPos(this, pos); }

    void setSize(std::pair<int,int> size) { m_backend->setWindowSize(this, size); }

    void setFrequency(double f) { m_backend->setFrequency(this,f); }

    void close_window() {
        m_want_to_close = true;
    }

    const std::type_info& getTypeInfo() const {
        return typeid(*this);
    }

    bool want_to_close() const  { return m_want_to_close; }

    bool getCloseOnQuit() const  { return m_closeOnQuit; }

    void setCloseOnQuit(bool b) { m_closeOnQuit = b; }

protected:
    WindowBackend * m_backend;
    std::string m_name;
    bool m_closeOnQuit;
    bool m_want_to_close;
};

}

