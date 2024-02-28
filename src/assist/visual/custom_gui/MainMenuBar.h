#pragma once

#include <memory>
#include <string>
#include <assist/visual/window/MainWindow.h>
#include <assist/visual/window/ImguiWindow.h>

namespace assist::visual {

class MenuBarItem {
public:

    typedef std::shared_ptr<MenuBarItem> SPtr;

    virtual void draw_menu(MainWindow * mw) = 0;

    virtual void loadFromXml(core::helper::TreeElement::SPtr ) {}

    virtual void saveToXml(core::helper::TreeElement::SPtr ) {}

    const std::string getClassName() { return core::helper::NameDecoder::decodeClassName(typeid(*this));	}
};

class MainMenuBar {
public:

    void draw_menu(MainWindow * mw) {
        if (ImGui::BeginMainMenuBar()) {
            for (unsigned i=0;i<m_menus.size();i++) {
                m_menus[i]->draw_menu(mw);
            }

            ImGui::EndMainMenuBar();
        }

        ImGui::SetCursorPosY(20);
    }

    static MainMenuBar * getMenuBar();

    template<class MENU, class... Args>
    void addMenu(Args... args) {
        m_menus.push_back(std::shared_ptr<MenuBarItem>(new MENU(args...)));
    }

    MainWindow * getMainWindow() { return m_main_window; }

    void setMainWindow(MainWindow * mw) { m_main_window = mw; }

    const std::vector<MenuBarItem::SPtr> & getMenuItems() { return m_menus; }

private:
    MainMenuBar() : m_main_window(NULL) {}

    std::vector<MenuBarItem::SPtr> m_menus;
    MainWindow * m_main_window;
};


}

