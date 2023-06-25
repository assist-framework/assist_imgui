#pragma once

#include <memory>
#include <string>
#include <assist/visual/MainWindow.h>
#include <assist/core/visual/imgui.h>
#include <imfilebrowser.h>
#include <assist/core/visual/Utils.h>

class ImGuiContext;

namespace assist::visual {

class ImGuiMainWindow;

class ImGuiMainWindow : public visual::MainWindow, public WindowGuiItem {
public:

    void mouse_button_callback(int button, int action, int mods) override {
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui_ImplGlfw_MouseButtonCallback(m_window,button,action,mods);
    }

    void cursor_position_callback(double xpos, double ypos) override {
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui_ImplGlfw_CursorPosCallback(m_window,xpos,ypos);
    }

    void scroll_callback(double xoffset, double yoffset) override {
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui_ImplGlfw_ScrollCallback(m_window,xoffset,yoffset);
    }

    void cursor_enter_callback(int entered) override {
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui_ImplGlfw_CursorEnterCallback(m_window,entered);
    }


//    IMGUI_IMPL_API void     ImGui_ImplGlfw_WindowFocusCallback(GLFWwindow* window, int focused);        // Since 1.84
//    IMGUI_IMPL_API void     ImGui_ImplGlfw_MonitorCallback(GLFWmonitor* monitor, int event);

    void key_callback(int key, int scancode, int action, int mods) override {
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui_ImplGlfw_KeyCallback(m_window,key,scancode,action,mods);
    }

    void character_callback(unsigned int codepoint) override {
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui_ImplGlfw_CharCallback(m_window,codepoint);
    }

    void window_size_callback(int /*width*/, int /*height*/) override {
//        ImGui::SetCurrentContext(m_imguicontext);
//        ImGui_ImplGlfw_(m_window,codepoint);
    }

    ImGuiMainWindow(const char * n);

    virtual ~ImGuiMainWindow();

    void draw_frame();

    void testKeys();

    virtual void draw() override;

    virtual bool init() override;

    static ImFontAtlas * getGlobalFont();

    const std::string & getName() override {
        return visual::MainWindow::getName();
    }

    void setName(const std::string & name) override {
        visual::MainWindow::setName(name);

        for (auto it=m_gui.cbegin();it!=m_gui.cend();it++) {
            (*it)->p_window.setValue(name);
        }
    }

    double getFrequency() {
        return visual::MainWindow::getFrequency();
    }

    void setFrequency(double f) {
        visual::MainWindow::setFrequency(f);
    }

private:
    ImGuiContext* m_imguicontext;

    ImGui::FileBrowser m_openFileDialog;
    ImGui::FileBrowser m_pluginFileDialog;
    ImGui::FileBrowser m_saveAsFileDialog;
//    unsigned item_current_idx_customgui;

    void doOpen();

    void doLoadPlugin();

    void doSave(std::string scene);

    void doSaveAs();

    void load(const std::string & filename);

    void draw_menu_bar();

};


}

