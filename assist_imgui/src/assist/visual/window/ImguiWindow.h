
#pragma once

#include <memory>
#include <vector>
#include <functional>
#include <memory>

#include <assist/core/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/vector.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <imfilebrowser.h>
// #include <assist/core/helper/XmlLoader.h>
#include <assist/visual/window/MainWindow.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/widget/WidgetData.h>

namespace assist::visual {

ImFontAtlas * getGlobalFont();

class BaseImguiWindow : public visual::MainWindow {
public:

    BaseImguiWindow()
    : m_imguicontext(NULL) {}

    virtual ~BaseImguiWindow() {
        if (m_imguicontext)
            ImGui::DestroyContext(m_imguicontext);
    }

    void createContext() override {
        m_imguicontext = ImGui::CreateContext(getGlobalFont());
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui::GetIO().IniFilename = NULL;
        setContext();
    }

    void setContext() override {
        ImGui::SetCurrentContext(m_imguicontext);
    }

    bool init() override {
        const char* glsl_version = "#version 130";
        if (! ImGui_ImplOpenGL3_Init(glsl_version)) {
            std::cerr << "cannot ImGui_ImplOpenGL3_Init" << std::endl;
            return false;
        }

        ImGuiIO& io = ImGui::GetIO();
        io.MouseDrawCursor = false;

        return true;
    }

    void draw_begin() override {
        ImGui_ImplOpenGL3_NewFrame();

        ImGui::NewFrame();

//        ImGuiIO& io = ImGui::GetIO();
    //    io.MouseDrawCursor = false;
//        std::cout << "MY MOUSE =" << io.MousePos.x << std::endl;

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(m_imguicontext->IO.DisplaySize);
        ImGui::Begin("Content", nullptr,
            ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoSavedSettings |
            ImGuiWindowFlags_NoBringToFrontOnFocus);
    }

    void draw_content() override {
        draw_window();
        showPopup();
    }

    void draw_end() override {
        ImGui::End();
        ImGui::EndFrame(); // <-- Added
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    virtual void draw_window() = 0;

    void addPopupWidget(std::function<bool()> w,const std::string & name) override {
        auto it = m_popup_widget.find(name);
        if (it!=m_popup_widget.cend()) return;
        m_popup_widget[name] = w;
    }

private:
    ImGuiContext* m_imguicontext;
    std::map<std::string,std::function<bool()>> m_popup_widget;

    void showPopup() {
        std::vector<std::string> toErase;

        for (auto it=m_popup_widget.cbegin();it!=m_popup_widget.cend();it++) {
            ImGui::PushID(&it->first);
            bool open = true;

            ImGui::SetNextWindowSize(ImVec2(400, 300), ImGuiCond_Appearing); // ou ImGuiCond_Once

            if (ImGui::Begin(it->first.c_str(), &open)) {
                if (!it->second()) //only if false becase if the function return true open can still be false if user wants to close the window
                    open = false;
            }
            ImGui::End();
            ImGui::PopID();

            if (!open) toErase.push_back(it->first);
        }

        for (auto it=toErase.cbegin();it!=toErase.cend();it++)
            m_popup_widget.erase(*it);
    }
};

class ImguiWindow : public BaseImguiWindow {
    friend class BaseCustomGUI;
public:

    void draw_window() override {
        std::vector<BaseCustomGUI*> gui;
        auto custom_gui = core::Context::getRootContext()->internalData().get_or_create<CustomGui>();
        for (auto it=custom_gui->getCustomGui().cbegin();it!=custom_gui->getCustomGui().cend();it++) {
            auto cgui = (*it);
            if (cgui->getWindowId() == getId()) gui.push_back(cgui.get());
        }

        if (gui.size()>1) {
            ImGui::BeginTabBar("MainTabBar",ImGuiTabBarFlags_Reorderable);

            std::set<BaseCustomGUI*> toClose;

            for (auto it = gui.cbegin(); it != gui.cend(); ++it) {
                BaseCustomGUI* custom_gui = *it;

                bool open = true;
                if (ImGui::BeginTabItem((custom_gui->getName()).c_str(), &open)) {
                    custom_gui->draw_from_window(this);
                    ImGui::EndTabItem();
                }

                if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                    std::cout << "CLICK" << std::endl;
                    ImGui::OpenPopup("TabContextMenu");
                }

                // Clic droit sur le dernier élément (le tab ici)
                if (ImGui::BeginPopup("TabContextMenu"))
                {
                    if (ImGui::MenuItem("Fermer"))
                    {
                        // Action sur clic du menu "Fermer"
                        // Par exemple : fermer le tab ou changer un flag
                    }

                    if (ImGui::MenuItem("Renommer"))
                    {
                        // Action pour renommer le tab
                    }

                    ImGui::EndPopup();
                }

                // if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                //     assist::core::helper::Scheduler::executeLater([custom_gui] {
                //         ImguiWindow * window;
                //         std::string name = std::string("external_window_") + std::to_string((long) &window);
                //         window = assist::visual::MainWindow::create<assist::visual::ImguiWindow>(name.c_str(), 25);
                //         if (window==NULL) {
                //             std::cerr << "Cannot create external glfw window" << std::endl;
                //             return;
                //         }
                //         custom_gui->setWindowId(window->getId());
                //     });
                // }

                if (!open)
                    toClose.insert((*it));
            }

            for (auto it=toClose.cbegin();it!=toClose.cend();it++) {
                (*it)->setWindowId(0);
            }

            ImGui::EndTabBar();
        } else if (gui.size()==1) {
            (*gui.begin())->draw_from_window(this);
        }
    }



};

}
