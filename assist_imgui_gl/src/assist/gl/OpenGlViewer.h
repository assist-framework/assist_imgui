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
        auto size_avail = ImGui::GetContentRegionAvail();
        float rightPaneWidth = size_avail.x-d_menuWidth.getValue();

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

        auto screenSize = ImVec2(rightPaneWidth,size_avail.y) * m_rendering_factor;

        ImGui::BeginChild("OpenGL", ImVec2(rightPaneWidth, 0), false);

        if (getInteraction())
            getInteraction()->draw();

        m_opengl.preDraw(screenSize.x,screenSize.y);
        m_menu.pre_draw_gl();
        m_opengl.doDraw();
        m_menu.post_draw_gl();
        m_opengl.postDraw();

        ImGui::EndChild();

        handleMouseEvents(ImGui::GetMousePos()-m_viewportTopLeft);
    }

    void handleMouseEvents(const ImVec2 & mouse_pos) {
//        auto mouse_pos = ImGui::GetMousePos();

//        if (mouse_pos.x<getViewPortTopLeft().x) return;
//        if (mouse_pos.y<getViewPortTopLeft().y) return;

        //Capture mouse event for GL camera settings
        // ImGui::SetItemUsingMouseWheel();
        ImGui::SetItemKeyOwner(ImGuiKey_MouseWheelY);

        if(ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            m_opengl.mouseLeftPressed(mouse_pos.x,mouse_pos.y);
        } else if(ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
            m_opengl.mouseRightPressed(mouse_pos.x,mouse_pos.y);
        } else if(ImGui::IsMouseClicked(ImGuiMouseButton_Middle)) {
            m_opengl.mouseMiddlePressed(mouse_pos.x,mouse_pos.y);
        } else if (ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
            m_opengl.mouseMoveEvent(mouse_pos.x,mouse_pos.y);
        } else if (ImGui::IsMouseDragging(ImGuiMouseButton_Right)) {
            m_opengl.mouseMoveEvent(mouse_pos.x,mouse_pos.y);
        } else if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            m_opengl.mouseLeftReleased();
        } else if (ImGui::IsMouseReleased(ImGuiMouseButton_Right)) {
            m_opengl.mouseRightReleased();
        } else if (ImGui::IsMouseReleased(ImGuiMouseButton_Middle)) {
            m_opengl.mouseMiddleReleased();
        } else {
            m_opengl.mouseMoveEvent(mouse_pos.x,mouse_pos.y);
        }

        float MW = ImGui::GetIO().MouseWheel;
        if(MW != 0.0) m_opengl.wheelEvent(ImGui::GetIO().MouseWheel);
    }

    void set_rendering_factor(double d) { m_rendering_factor = d; }

    const ImVec2 & getViewPortTopLeft() { return m_viewportTopLeft; }

    BaseCamera * getCamera() { return m_opengl.getCamera(); }

    BaseInteraction * getInteraction() { return m_opengl.getInteraction();}

    void clearCamera() {
        m_local_camera = NULL;
        m_opengl.setCamera(NULL);
    }

    void setDynamicCamera(std::shared_ptr<BaseCamera> lc) {
        m_local_camera = lc;
        m_opengl.setCamera(lc.get());
    }

    void setModelCamera(BaseCamera * lc) {
        m_local_camera = NULL;
        m_opengl.setCamera(lc);
    }

    void clearInteraction() {
        m_local_interaction = NULL;
        m_opengl.setInteraction(NULL);
    }

    void setDynamicInteraction(std::shared_ptr<BaseInteraction> li) {
        m_local_interaction = li;
        m_opengl.setInteraction(li.get());
    }

    void setModelInteraction(BaseInteraction * li) {
        m_local_interaction = NULL;
        m_opengl.setInteraction(li);
    }

    bool isDynamicCamera() { return m_local_camera != NULL; }

    bool isDynamicInteraction() { return m_local_interaction != NULL; }

    GLRenderingFrame * getFrame() { return &m_opengl; }

    GLMenu * getMenu() { return &m_menu; }

private:
    ImVec2 m_viewportTopLeft;
    double m_rendering_factor;

    GLRenderingFrame m_opengl;
    GLMenu m_menu;

    std::shared_ptr<BaseCamera> m_local_camera; //in cast the camera was created by the factory --> keep the pointer
    std::shared_ptr<BaseInteraction> m_local_interaction; //in cast the camera was created by the factory

};

}

