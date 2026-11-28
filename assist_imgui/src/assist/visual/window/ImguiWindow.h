
#pragma once

#include <assist/visual/window/VideoRecorder.h>
#include <memory>
#include <vector>
#include <functional>
#include <atomic>
#include <memory>

#include <assist/core/model/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/vector.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <imfilebrowser.h>
#include <assist/visual/window/MainWindow.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/widget/WidgetData.h>

namespace assist::visual {

//ImFontAtlas * getGlobalFont();

class BaseImguiWindow : public visual::MainWindow {
public:

    BaseImguiWindow()
    : m_imguicontext(NULL) {}

    ~BaseImguiWindow() override {
        if (VideoRecorder::instance() && VideoRecorder::instance()->records(this))
            VideoRecorder::instance()->stop();
        if (m_imguicontext)
            ImGui::DestroyContext(m_imguicontext);
    }

    void createContext() override {
        m_imguicontext = ImGui::CreateContext();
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

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(m_imguicontext->IO.DisplaySize);
        ImGui::Begin("Content", nullptr,
            ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoSavedSettings |
            ImGuiWindowFlags_NoBringToFrontOnFocus);
    }

    void draw_content() override {
        visual::MenuBar::draw_menu(this);
        draw_window();
        showPopup();
    }

    void draw_end() override {
        ImGui::End();
        ImGui::EndFrame(); // <-- Added
        ImGui::Render();
        auto* draw = ImGui::GetDrawData();
        const ImVec2 density = draw->FramebufferScale;
        const auto native = nativeFramebufferScale();
        if (native.first > 0.0f && native.second > 0.0f)
            draw->FramebufferScale = ImVec2(native.first, native.second);
        ImGui_ImplOpenGL3_RenderDrawData(draw);
        draw->FramebufferScale = density;
        // The native backend can now replay this frame's draw data into an
        // export framebuffer, without evaluating widgets a second time.
    }

    virtual void draw_window() = 0;

    void addPopupWidget(std::function<bool()> w,const std::string & name) override {
        auto it = m_popup_widget.find(name);
        if (it!=m_popup_widget.cend()) return;
        m_popup_widget[name] = w;
    }

//    ImFontAtlas * getFont() { return &m_font_atlas; }

protected:
    ImGuiContext* m_imguicontext;
    std::map<std::string,std::function<bool()>> m_popup_widget;
//    ImFontAtlas m_font_atlas;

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

    void selectTab(const std::string& name) override { m_selectedTab = name; }

    void draw_window() override {
        std::vector<BaseCustomGUI*> gui;
        auto custom_gui = core::RootContext::getRootContext()->internalData().get_or_create<CustomGuiContainer>();
        for (auto it=custom_gui->getCustomGui().cbegin();it!=custom_gui->getCustomGui().cend();it++) {
            auto cgui = (*it);
            if (cgui->getWindowId() == getId()) gui.push_back(cgui.get());
        }

        if (gui.size()==0) {
            custom_gui->draw_default_gui(this);
        } else if (gui.size()>1) {
            ImGui::BeginTabBar("MainTabBar",ImGuiTabBarFlags_Reorderable);

            std::set<BaseCustomGUI*> toClose;
            BaseCustomGUI* doubleClickGui = NULL;

            for (auto it = gui.cbegin(); it != gui.cend(); ++it) {
                BaseCustomGUI* custom_gui = *it;

                bool open = true;
                const bool select = m_selectedTab == custom_gui->getName();
                if (ImGui::BeginTabItem((custom_gui->getName()).c_str(), &open,
                        select ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None)) {

                    if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                        doubleClickGui = custom_gui;
                    }

                    custom_gui->draw_from_window(this);
                    ImGui::EndTabItem();
                }

                if (!open)
                    toClose.insert((*it));
            }

            ImGui::EndTabBar();
            m_selectedTab.clear();

            for (auto it=toClose.cbegin();it!=toClose.cend();it++) {
                (*it)->setWindowId(0);
            }

            if (doubleClickGui) {
                assist::core::helper::Scheduler::executeLater([doubleClickGui] {
                    ImguiWindow * window;
                    static std::atomic_size_t nextWindowId{0};
                    std::string name = "external_window_" +
                        std::to_string(nextWindowId.fetch_add(1, std::memory_order_relaxed));
                    window = assist::visual::MainWindow::create<assist::visual::ImguiWindow>(name.c_str(), 25);
                    if (window==NULL) {
                        std::cerr << "Cannot create external glfw window" << std::endl;
                        return;
                    }
                    doubleClickGui->setWindowId(window->getId());
                });
            }

        } else if (gui.size()==1) {
            (*gui.begin())->draw_from_window(this);
        }
    }

private:
    std::string m_selectedTab;



};

}
