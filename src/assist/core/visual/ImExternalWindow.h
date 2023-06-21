#pragma once

#include <memory>
#include <string>
#include <assist/visual/MainWindow.h>
#include <assist/core/visual/imgui.h>
#include <assist/core/visual/custom_gui/BaseMainGui.h>

namespace assist::visual {

class BaseImExternalMainWindow : public visual::MainWindow {
public:

    BaseImExternalMainWindow(const char * name);

    virtual ~BaseImExternalMainWindow();

    virtual void internal_draw() = 0;

    virtual bool internal_init() = 0;

    virtual void draw() override;

    virtual bool init() override;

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

private:
    ImGuiContext* m_imguicontext;

};

class ImExternalMainWindow : public BaseImExternalMainWindow {
public:
    ImExternalMainWindow(FlowView *fw, BaseCustomGUI* f);

    void internal_draw() override {
        ImGui::BeginChild((char*) m_frame);
        m_frame->draw(m_flow_view);
        ImGui::EndChild();

    }

    bool internal_init() override {
        return true;
    }

private:
    BaseCustomGUI* m_frame;
    FlowView * m_flow_view;
};

}

