#pragma once

#include <memory>
#include <string>
#include <functional>
#include <map>
#include <iostream>
#include <assist/visual/imgui.h>

namespace assist::visual {

class BaseMenuBar {
public:
    typedef std::shared_ptr<BaseMenuBar>SPtr;

    virtual void draw() = 0;

    virtual void update() {}

};

class MenuBarItem : public BaseMenuBar {
public:
    typedef std::shared_ptr<MenuBarItem>SPtr;

    MenuBarItem(std::string n,std::function<void()> f)
    : m_name(n)
    , m_function(f) {}

    virtual void draw() {
        if (ImGui::MenuItem(m_name.c_str())) {
            m_function();
        }
    }

private:
    const std::string m_name;
    const std::function<void()> m_function;
};

class SubMenuBar : public BaseMenuBar {
    friend class MenuBar;
public:
    typedef std::shared_ptr<SubMenuBar>SPtr;

    SubMenuBar(std::string n) : m_name(n) {}

    virtual void draw() {
        if (ImGui::BeginMenu(m_name.c_str())) {
            draw_child();
            ImGui::EndMenu();
        }
    }

    void addItem(BaseMenuBar::SPtr m) {
        m_childs.push_back(m);
    }

    void addItem(std::string s,std::function<void()> f) {
        m_childs.push_back(MenuBarItem::SPtr(new MenuBarItem(s,f)));
    }

    SubMenuBar::SPtr childMenu(std::string s) {
        for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
            if (auto sub_menu = std::dynamic_pointer_cast<SubMenuBar>(*it)) {
                if (sub_menu->m_name == s)
                    return sub_menu;
            }
        }

        SubMenuBar::SPtr menu(new SubMenuBar(s));
        m_childs.push_back(menu);
        return menu;
    }

    void update() override {
        for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
            (*it)->update();
        }
    }

private:
    const std::string m_name;
    std::vector<BaseMenuBar::SPtr> m_childs;

    SubMenuBar() {}

    void draw_child() {
        for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
            (*it)->draw();
        }
    }
};


class MenuBar {
public:

    typedef std::shared_ptr<MenuBar> SPtr;

    static void draw_menu() {
        getMenu().update();

        if (ImGui::BeginMainMenuBar()) {
            getMenu().draw_child();
            ImGui::EndMainMenuBar();
        }

        ImGui::SetCursorPosY(20);
    }

    static SubMenuBar & getMenu() {
        static SubMenuBar s_menus;
        return s_menus;
    }

    static std::map<ImGuiKey,std::function<void()> > & getShortCut() {
        static std::map<ImGuiKey,std::function<void()> > s_shortcut;
        return s_shortcut;
    }
};


}

