#pragma once

#include <memory>
#include <string>
#include <assist/visual/MainWindow.h>
#include <assist/visual/ImguiWindow.h>
#include <assist/visual/custom_gui/CustomGUI/CustomGuiContext.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/visual/custom_gui/CustomGUI/Utils.h>

namespace assist::visual {

class MenuBarItem {
public:

    typedef std::shared_ptr<MenuBarItem> SPtr;

    virtual void draw(MainWindow * mw) = 0;

};

class MainMenuBar {
public:

    void draw_menu(MainWindow * mw) {
        if (ImGui::BeginMainMenuBar()) {
            for (unsigned i=0;i<m_menus.size();i++) {
                m_menus[i]->draw(mw);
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

private:
    MainMenuBar() {}

    std::vector<MenuBarItem::SPtr> m_menus;
};


}

