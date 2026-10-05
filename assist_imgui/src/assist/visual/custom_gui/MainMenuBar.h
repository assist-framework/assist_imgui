#pragma once

#include <memory>
#include <string>
#include <functional>
#include <map>
#include <vector>
#include <assist/visual/imgui.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/visual/window/MainWindow.h>
#include <assist/visual/window/VideoRecorder.h>

namespace assist::visual {

class BaseMenuBar {
public:
    typedef std::shared_ptr<BaseMenuBar>SPtr;

    virtual ~BaseMenuBar() {}

    virtual void draw() = 0;

    virtual void update() {}

};

class MenuBarItem : public BaseMenuBar {
public:
    typedef std::shared_ptr<MenuBarItem>SPtr;

    MenuBarItem(std::string n)
    : m_name(n) {}

    ~MenuBarItem() override {}

    void draw() override {
        if (ImGui::MenuItem(m_name.c_str())) {
            select();
        }
    }

    virtual void select() = 0;

private:
    const std::string m_name;
};

class SubMenuBar : public BaseMenuBar {
    friend class MenuBar;
public:
    typedef std::shared_ptr<SubMenuBar>SPtr;

    SubMenuBar(std::string n) : m_name(n) {}

    ~SubMenuBar() override {}

    void draw() override {
        if (ImGui::BeginMenu(m_name.c_str())) {
            draw_menu();
            draw_child();
            ImGui::EndMenu();
        }
    }

    void addItem(BaseMenuBar::SPtr m) {
        m_childs.push_back(m);
    }

    virtual void draw_menu() {}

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
        for (unsigned i=0;i<m_childs.size();i++) {
            m_childs[i]->draw();
        }
    }
};


class MenuBar {
public:

    typedef std::shared_ptr<MenuBar> SPtr;

    virtual ~MenuBar() {}

    static void draw_menu() {
        getMenu().update();

        if (ImGui::BeginMainMenuBar()) {
            getMenu().draw_child();

            float rightAlignX = ImGui::GetWindowPos().x + ImGui::GetWindowContentRegionMax().x
                - 120 - ImGui::GetStyle().ItemSpacing.x
                - 20 - ImGui::GetStyle().ItemSpacing.x
                - (VideoRecorder::instance() ? 20 + ImGui::GetStyle().ItemSpacing.x : 0);
            ImGui::SetCursorScreenPos(ImVec2(rightAlignX, ImGui::GetCursorScreenPos().y));

            float s = ImGui::GetStyle().FontScaleDpi;
            ImGui::PushItemWidth(100);
            if (ImGui::InputFloat("##FontScaleDpi",&s,0.1,ImGuiInputTextFlags_EnterReturnsTrue)) {
                ImGui::GetStyle().FontScaleDpi = s;
            }
            ImGui::PopItemWidth();


            if (VideoRecorder::instance()) {
                ImGui::SameLine();
                draw_record_button();
            }

            ImGui::SameLine();
            draw_screenshot_button();

            ImGui::SameLine();

            ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.8f, 0.1f, 0.1f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.9f, 0.2f, 0.2f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive,  ImVec4(0.7f, 0.0f, 0.0f, 1.0f));

            if (ImGui::Button("X", ImVec2(20, 20))) {
                if (VideoRecorder::instance()) VideoRecorder::instance()->stop();
                assist::core::helper::Scheduler::stop();
            }

            if (ImGui::IsItemHovered())
                ImGui::SetTooltip("Close application");

            ImGui::PopStyleColor(3);

            ImGui::EndMainMenuBar();
        }

        ImGui::SetCursorPosY(20);
        ImGui::Dummy(ImVec2(0,0));
    }

    struct RecordingSettings {
        int fps = 30;
        int quality = 23; // H.264 CRF: lower is better.
    };

    // The ImGui layer owns the always-present File menu while applications
    // provide the actual document operations. This keeps File/Open/Save/Save As
    // visible even when no AST/parser plugin has been loaded yet.
    struct FileActions {
        std::function<void(const std::string &)> open;
        std::function<void(const std::string &)> save;
        std::function<std::vector<std::string>()> extensions;
    };

    static RecordingSettings& recordingSettings();
    static FileActions& fileActions();
    static void draw_record_button();
    static void draw_screenshot_button();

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
