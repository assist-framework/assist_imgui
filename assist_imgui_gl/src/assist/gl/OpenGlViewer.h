#pragma once

#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/visual/imgui.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/GLMenu.h>
#include <assist/gl/GLRenderingFrame.h>

//#define RENDER_BUFFER

namespace assist::gl {

class OpenGlViewer : public visual::BaseCustomGUI {
public:

    Params<float> d_menuWidth;

    OpenGlViewer()
    : d_menuWidth(initParams(&d_menuWidth,200.0f,"menu_width","menu width"))
    , m_rendering_factor(1.0)
    , m_menu(this) {
        m_local_interaction = NULL;
        m_local_camera = CameraFactory::create("AbsoluteCamera");
        m_local_camera->resetCamera();

        m_opengl.setCamera(m_local_camera.get());
    }

//    void setBackground(const Vec3f & back) {
//        m_background = back;
//    }

    void draw(visual::MainWindow * /*mw*/) override {

        float rightPaneWidth = ImGui::GetContentRegionAvail().x-d_menuWidth.getValue();

        float menuW = d_menuWidth.getValue();
        visual::Splitter("##Splitter", true, 4.0f, &menuW, &rightPaneWidth, MINIMUM_SPLITTER_WIDTH, MINIMUM_SPLITTER_WIDTH);
        d_menuWidth.setValue(menuW);


        ImGui::BeginChild("Selection", ImVec2(menuW, 0), false);
        if (d_menuWidth.getValue()>MINIMUM_SPLITTER_WIDTH) {
            m_menu.draw_menu();
        }

        ImGui::EndChild();
        ImGui::SameLine();

        m_viewportTopLeft = ImGui::GetCursorScreenPos();

        auto screenSize = ImGui::GetWindowSize() * m_rendering_factor;

        ImGui::BeginChild("OpenGL", ImVec2(rightPaneWidth, 0), false);

        m_opengl.preDraw(screenSize.x,screenSize.y);
        m_menu.pre_draw_gl();
        m_opengl.doDraw();
        m_menu.post_draw_gl();
        m_opengl.postDraw();

        ImGui::EndChild();

        handleMouseEvents(ImGui::GetMousePos());
    }

    void handleMouseEvents(const ImVec2 & mouse_pos) {
//        auto mouse_pos = ImGui::GetMousePos();

        if (mouse_pos.x<getViewPortTopLeft().x) return;
        if (mouse_pos.y<getViewPortTopLeft().y) return;

        //Capture mouse event for GL camera settings
        // ImGui::SetItemUsingMouseWheel();
        ImGui::SetItemKeyOwner(ImGuiKey_MouseWheelY);

        if(ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            m_opengl.mouseLeftPressed(mouse_pos.x,mouse_pos.y);
        } else if(ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
            m_opengl.mouseRightPressed(mouse_pos.x,mouse_pos.y);
        } else if (ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
            m_opengl.mouseMoveEvent(mouse_pos.x,mouse_pos.y);
        } else if (ImGui::IsMouseDragging(ImGuiMouseButton_Right)) {
            m_opengl.mouseMoveEvent(mouse_pos.x,mouse_pos.y);
        } else if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            m_opengl.mouseLeftReleased();
        } else if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            m_opengl.mouseRightReleased();
        }

        float MW = ImGui::GetIO().MouseWheel;
        if(MW != 0.0) m_opengl.wheelEvent(ImGui::GetIO().MouseWheel);
    }

    void set_rendering_factor(double d) { m_rendering_factor = d; }

    const ImVec2 & getViewPortTopLeft() { return m_viewportTopLeft; }

    BaseCamera * getCamera() { return m_opengl.getCamera(); }

    BaseInteraction * getInteraction() { return m_opengl.getInteraction();}

    void setCamera(std::shared_ptr<BaseCamera> lc,BaseCamera * c) {
        m_local_camera = lc;
        m_opengl.setCamera(c);
    }

    void setInteraction(std::shared_ptr<BaseInteraction> li,BaseInteraction * i) {
        m_local_interaction = li;
        m_opengl.setInteraction(i);
    }

    DisplayFlag & getDisplayFlag() { return m_opengl.getDisplayFlag(); }

    GLRenderingFrame * getFrame() { return &m_opengl; }

private:
    ImVec2 m_viewportTopLeft;
    double m_rendering_factor;

    GLRenderingFrame m_opengl;
    GLMenu m_menu;

    std::shared_ptr<BaseCamera> m_local_camera; //in cast the camera was created by the factory --> keep the pointer
    std::shared_ptr<BaseInteraction> m_local_interaction; //in cast the camera was created by the factory

};

}

