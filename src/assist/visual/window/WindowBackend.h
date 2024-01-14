#pragma once

#include <memory>
#include <assist/core/Context.h>

namespace assist::visual {

class MainWindow;
class BaseCustomGUI;

//class MenuBar {
//public:
//    virtual void draw_menu(MainWindow * mw) = 0;
//};

class WindowBackend {
public:

//    WindowBackend() : m_menu(NULL) {}

    virtual std::pair<int,int> getWindowPos(MainWindow * mw) = 0;

    virtual std::pair<int,int> getWindowSize(MainWindow * mw) = 0;

    virtual std::string getWindowName(MainWindow * mw) = 0;

    virtual double getFrequency(MainWindow * mw) = 0;

    virtual void setWindowPos(MainWindow * mw, std::pair<int,int> pos) = 0;

    virtual void setWindowSize(MainWindow * mw, std::pair<int,int> size) = 0;

    virtual void setWindowName(MainWindow * mw, const std::string & name) = 0;

    virtual void setFrequency(MainWindow * mw, double f) = 0;

    virtual bool createWindow(const char * name, MainWindow * mw,double f) = 0;

    virtual MainWindow * getWindow(BaseCustomGUI * mw) = 0;

    virtual MainWindow * getWindow(const std::string & name) = 0;

    virtual void del_custom_gui_from_windows(BaseCustomGUI * gui) = 0;

    virtual void setWindow(BaseCustomGUI * gui, MainWindow * mw) = 0;

    virtual void setWindow(BaseCustomGUI * gui, const std::string & name) = 0;

    virtual const std::set<BaseCustomGUI*> & getCustomGui(MainWindow * ) = 0;

    virtual void getMainWindows(std::vector<MainWindow *> & mw) = 0;

    void clearCustomGui();

    void add_custom_gui(BaseCustomGUI*);

    void del_custom_gui(BaseCustomGUI*);

    const std::set<BaseCustomGUI*> & getCustomGui() { return m_custom_gui; }

    virtual void loadFromXml(core::helper::TreeElement::SPtr currXmlElem) = 0;

    virtual void saveToXml(core::helper::TreeElement::SPtr currXmlElem) = 0;

    virtual void openWindows() {}

protected:
    std::set<BaseCustomGUI*> m_custom_gui;
};

}

