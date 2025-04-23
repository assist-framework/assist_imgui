#pragma once

#include <memory>
#include <assist/core/Context.h>
#include <assist/visual/window/WindowBackend.h>
#include <assist/visual/widget/WidgetData.h>

namespace assist::visual {

class BaseCustomGUI;
class MainWindow;

class Backend : public core::InternalDataContainer::InternalData {
public:

    class WindowBackendCallback {
    public:
        virtual bool callback_backend(WindowBackend *) = 0;
    };

    Backend()
    : m_backend(NULL) {

    }

    inline WindowBackend * getBackend() { return m_backend; }

    inline void setBackend(WindowBackend * b) {
        m_backend = b;

        // if (m_loadedXMLElements)
            // loadBackendFromXML(m_loadedXMLElements);

        for (auto it=m_callback.cbegin();it!=m_callback.cend();it++)
            (*it)->callback_backend(m_backend);
    }

    inline void addWindowBackendCallback(WindowBackendCallback * l) { m_callback.insert(l); }

    inline const std::set<BaseCustomGUI*> & getCustomGui(MainWindow * mw) {
        if (m_backend) return m_backend->getCustomGui(mw);
        static std::set<BaseCustomGUI*> res;
        return res;
    }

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

    inline void remove_from_all_windows(BaseCustomGUI * gui) {
        if (m_backend) m_backend->remove_from_all_windows(gui);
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
        if (m_backend) return m_backend->createWindow(name,mw,f);
        return false;
    }

    inline void setWindow(BaseCustomGUI * gui, MainWindow * mw) {
        if (m_backend) m_backend->setWindow(gui,mw);
    }

    inline void setWindow(BaseCustomGUI * gui, const std::string & name) {
        if (m_backend) m_backend->setWindow(gui,name);
    }

    inline void beginWindow(MainWindow * m) {
        if (m_backend) m_backend->beginWindow(m);
    }

    inline void endWindow() {
        if (m_backend) m_backend->endWindow();
    }

    inline MainWindow * getWindow(BaseCustomGUI * mw) {
        if (m_backend) return m_backend->getWindow(mw);
        return NULL;
    }

    inline MainWindow * getWindow(const std::string & name) {
        if (m_backend) return m_backend->getWindow(name);
        return NULL;
    }

    inline void getMainWindows(std::vector<MainWindow *> & mw) {
        if (m_backend) m_backend->getMainWindows(mw);
    }

    inline MainWindow * getActiveWindow() {
        if (m_backend) return m_backend->getActiveWindow();
        return NULL;
    }


    // void loadFromXml(core::helper::TreeElement::SPtr currXmlElem) override {
    //     if (currXmlElem == NULL) return;
    //     loadBackendFromXML(currXmlElem);
    // }

    // void saveToXml(core::helper::TreeElement::SPtr currXmlElem) override {
    //     auto backend = core::helper::TreeElement::create("Backend");

    //     if (m_backend)
    //         m_backend->saveToXml(backend);

    //     if (! backend->childs().empty()) {
    //         currXmlElem->insertEndChild(backend);
    //     }
    // }

protected:
    WindowBackend * m_backend;
    std::set<WindowBackendCallback *> m_callback;

    // void loadBackendFromXML(core::helper::TreeElement::SPtr currXmlElem) {
    //     if (m_backend == NULL) return;

    //     for (unsigned i=0;i<currXmlElem->childs().size();i++) {
    //         if (currXmlElem->childs()[i]->Value() == m_backend->getClassName()) {
    //             m_backend->loadFromXml(currXmlElem->childs()[i]);
    //             currXmlElem->removeChild(currXmlElem->childs()[i]);
    //             return;
    //         }
    //     }
    // }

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
    : m_want_to_close(false)
    {}

    virtual ~MainWindow() {
        if (!m_want_to_close) {
            std::cerr << "ERROR DELETING WHILE STILL IN SCHEDULER" << std::endl;
        }
    }

    virtual bool init() = 0;

    virtual void setContext() = 0;

    virtual void addPopupWidget(visual::BaseWidget::SPtr w,const std::string & name) = 0;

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

    void draw_window();

    static Backend * getBackend();

    static MainWindow * getActiveWindow();

protected:
    bool m_want_to_close;

    virtual void draw_begin() = 0;

    virtual void draw_content() = 0;

    virtual void draw_end() = 0;

};

}

