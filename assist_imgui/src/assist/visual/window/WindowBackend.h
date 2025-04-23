#pragma once

#include <memory>
#include <assist/core/Context.h>

namespace assist::visual {

class MainWindow;
class BaseCustomGUI;

class WindowBackend {
public:

    WindowBackend() : m_active_window(NULL) {}

    virtual std::pair<int,int> getWindowPos(MainWindow * mw) = 0;

    virtual std::pair<int,int> getWindowSize(MainWindow * mw) = 0;

    virtual std::string getWindowName(MainWindow * mw) = 0;

    virtual std::string getClassName() = 0;

    virtual double getFrequency(MainWindow * mw) = 0;

    virtual void setWindowPos(MainWindow * mw, const std::pair<int,int> & pos) = 0;

    virtual void setWindowSize(MainWindow * mw, const std::pair<int,int> & size) = 0;

    virtual void setWindowName(MainWindow * mw, const std::string & name) = 0;

    virtual void setFrequency(MainWindow * mw, double f) = 0;

    virtual bool createWindow(const char * name, MainWindow * mw,double f) = 0;

    virtual MainWindow * getWindow(BaseCustomGUI * mw) = 0;

    virtual MainWindow * getWindow(const std::string & name) = 0;

    virtual void setWindow(BaseCustomGUI * gui, MainWindow * mw) = 0;

    virtual void setWindow(BaseCustomGUI * gui, const std::string & name) = 0;

    virtual const std::set<BaseCustomGUI*> & getCustomGui(MainWindow * ) = 0;

    virtual void getMainWindows(std::vector<MainWindow *> & mw) = 0;

    virtual void remove_from_all_windows(BaseCustomGUI * gui) = 0;

    // virtual void loadFromXml(core::helper::TreeElement::SPtr currXmlElem) = 0;

    // virtual void saveToXml(core::helper::TreeElement::SPtr currXmlElem) = 0;

    virtual unsigned getNbMainWindows() = 0;

    virtual void loadWindowsFomXML() = 0;

    void beginWindow(MainWindow * m) { m_active_window = m; }

    void endWindow() { m_active_window = NULL; }

    MainWindow * getActiveWindow() { return m_active_window; }

protected:
    MainWindow * m_active_window;
};

}

