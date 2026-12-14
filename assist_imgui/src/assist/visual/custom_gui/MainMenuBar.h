#pragma once

#include <memory>
#include <string>
#include <functional>
#include <map>
#include <set>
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

    static void draw_menu(MainWindow* window = nullptr) {
        getMenu().update();

        if (ImGui::BeginMainMenuBar()) {
            draw_ordered_menus(window);

            // Count actual Scheduler::step() loop iterations, not render frames.
            const unsigned schedulerFps = core::helper::Scheduler::getFPS();
            const bool hasRecorder = static_cast<bool>(VideoRecorder::instance());
            const bool canSplitViews = window && window->supportsViewSplit();
            const float itemSpacing = ImGui::GetStyle().ItemSpacing.x;
            // GetWindowContentRegionMax() already excludes the right window
            // padding. Subtracting WindowPadding again left an extra gap next
            // to the close button (roughly half the button's width).
            const float rightEdge = ImGui::GetWindowPos().x
                + ImGui::GetWindowContentRegionMax().x;
            const ImVec2 cursor = ImGui::GetCursorScreenPos();
            const float availableWidth = rightEdge - cursor.x;

            // Measure the *actual* FPS text, not a fixed number of digits.
            // Keep the close button inside the menu even when the value grows.
            std::string fpsLabel = "Scheduler: " + std::to_string(schedulerFps) + " FPS";
            float zoomWidth = 100.0f;
            const float buttonCount = (hasRecorder ? 3.0f : 2.0f)
                + (canSplitViews ? 3.0f : 0.0f);
            const auto controlsWidth = [&]() {
                return ImGui::CalcTextSize(fpsLabel.c_str()).x + zoomWidth
                    + buttonCount * 20.0f + (buttonCount + 1.0f) * itemSpacing;
            };
            if (controlsWidth() > availableWidth) {
                // Compact label and zoom field for narrow application windows.
                fpsLabel = std::to_string(schedulerFps) + " FPS";
                zoomWidth = std::max(55.0f,
                    std::min(100.0f, zoomWidth + availableWidth - controlsWidth()));
            }
            const float alignedX = rightEdge - controlsWidth();
            if (alignedX > cursor.x)
                ImGui::SetCursorScreenPos(ImVec2(alignedX, cursor.y));

            ImGui::TextUnformatted(fpsLabel.c_str());
            if (ImGui::IsItemHovered())
                ImGui::SetTooltip("Main scheduler loop iterations per second (not render FPS or simulation steps).");

            ImGui::SameLine();
            // The actual window is passed by BaseImguiWindow; do not use the
            // focused native window when drawing an unfocused window.
            float s = window ? window->getUiScale() : 1.0f;
            ImGui::BeginDisabled(window == nullptr);
            ImGui::PushItemWidth(zoomWidth);
            if (ImGui::InputFloat("##WindowUiScale", &s, 0.1f, 0.25f, "%.2f",
                                  ImGuiInputTextFlags_EnterReturnsTrue) && window) {
                window->setUiScale(s);
            }
            ImGui::PopItemWidth();
            ImGui::EndDisabled();
            if (ImGui::IsItemHovered())
                ImGui::SetTooltip("Global interface zoom (1.00 = automatic monitor DPI).");

            if (hasRecorder) {
                ImGui::SameLine();
                draw_record_button();
            }

            ImGui::SameLine();
            draw_screenshot_button();

            if (canSplitViews) {
                ImGui::SameLine();
                draw_split_view_button(window);
            }

            ImGui::SameLine();
            // Defensive bound for very narrow windows or unusually large FPS
            // values: the close button must remain fully inside the menu.
            const ImVec2 closeCursor = ImGui::GetCursorScreenPos();
            if (closeCursor.x + 20.0f > rightEdge)
                ImGui::SetCursorScreenPos(ImVec2(rightEdge - 20.0f, closeCursor.y));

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
        int quality = 18; // H.264 CRF: lower is better.
        int outputWidth = 0; // Native framebuffer; positive values preserve aspect ratio.
        std::set<std::size_t> windows;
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
    static void draw_view_menu(MainWindow* window);
    static void draw_ordered_menus(MainWindow* window);
    static void draw_split_view_button(MainWindow* window);

    static SubMenuBar & getMenu();
    static std::map<ImGuiKey, std::function<void()>> & getShortCut();
};


}
