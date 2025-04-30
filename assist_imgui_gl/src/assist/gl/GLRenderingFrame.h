#pragma once

#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/visual/imgui.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/GLMenu.h>

//#define RENDER_BUFFER


namespace assist::gl {

class GLRenderingFrame : public core::InternalDataOwner  {
public:

    GLRenderingFrame()
    : m_display_flag(this) {
        m_imageTexture = 0;
        m_frameBuff = 0;
        m_depthBuff = 0;

        m_interaction = NULL;
        m_camera = NULL;
    }

    virtual ~GLRenderingFrame()	{
        deleteBuffers();
    }

    core::InternalDataContainer & internalData() override { return m_display_flag; }

    void deleteBuffers() {
        if (m_imageTexture) glDeleteTextures(1,&m_imageTexture);
        if (m_frameBuff) glDeleteFramebuffers(1,&m_frameBuff);

#ifdef RENDER_BUFFER
        if (m_depthBuff) glDeleteRenderbuffers(1,&m_depthBuff);
#else
        if (m_depthBuff) glDeleteTextures(1,&m_depthBuff);
#endif

        m_imageTexture = 0;
        m_depthBuff = 0;
        m_frameBuff = 0;
    }

    void initVisual(const ImVec2 & screenSize) {
        deleteBuffers();

        //        GLint prev_frame;
        //        glGetIntegerv(GL_FRAMEBUFFER_BLEND, &prev_frame);

        glGenFramebuffers(1, &m_frameBuff);
        glBindFramebuffer(GL_FRAMEBUFFER, m_frameBuff);

        glGenTextures(1, &m_imageTexture);
        glBindTexture(GL_TEXTURE_2D, m_imageTexture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA ,  screenSize.x, screenSize.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_imageTexture, 0);

        // Set the list of draw buffers.
        GLenum DrawBuffers[1] = {GL_COLOR_ATTACHMENT0};
        glDrawBuffers(1, DrawBuffers); // "1" is the size of DrawBuffers

#ifdef RENDER_BUFFER
        //Allocate and bind renderbuffers to framebuffer's depth attachment:
        //allocate renderbuffer name:
        glGenRenderbuffers(1, &m_depthBuff);
        glBindRenderbuffer(GL_RENDERBUFFER, m_depthBuff);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, screenSize.x, screenSize.y);
        glBindRenderbuffer(GL_RENDERBUFFER, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, m_depthBuff);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_depthBuff);
#else
        glGenTextures(1, &m_depthBuff);
        glBindTexture(GL_TEXTURE_2D, m_depthBuff);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, screenSize.x, screenSize.y, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_BYTE, NULL);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, m_depthBuff, 0);
#endif

        //restore
        //        glBindTexture(GL_TEXTURE_2D, prev_tex);
        //        glBindFramebuffer(GL_FRAMEBUFFER, prev_frame);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        //        glBindRenderbuffer(GL_RENDERBUFFER, 0);

        //        m_context_gl.setViewPort(screenSize.x,screenSize.y);

        if (m_camera)
            m_camera->resetCamera();
    }


    const char* GetGlExtensionsList()
    {
        return reinterpret_cast<const char*>(glGetString(GL_EXTENSIONS));
    }


    bool CanUseGlExtension(const std::string& ext)
    {
        const char * extensions = GetGlExtensionsList();
        if( extensions && std::string(extensions).find( ext ) != std::string::npos )
            return true;
        return false;
    }

    void resizeViewport(const ImVec2 & screenSize) {
        if (m_viewportSize.x != screenSize.x || m_viewportSize.y != screenSize.y) {
            initVisual(screenSize);
            m_viewportSize = screenSize;
        }
    }

    const std::type_info& getTypeInfo() const { return typeid(*this); }

    void draw() {
        if (! CanUseGlExtension( "GL_ARB_vertex_buffer_object" )) return;

        //        ImGui::BeginChild("Render",ImVec2(0, 0), false, ImGuiWindowFlags_NoMove /* Don't move when mouse is dragged over the image, to allow camera motion */);
        //        GLint prev_tex;
        //        glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev_tex);

        //        GLint prev_frame;
        //        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prev_frame);

        ImGui::BeginChild("OpenGL");

        glBindFramebuffer(GL_FRAMEBUFFER, m_frameBuff);
        glBindTexture(GL_TEXTURE_2D, m_imageTexture);

        glViewport(0, 0, m_viewportSize.x,m_viewportSize.y);

        // Poor filtering. Needed !
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);

        //        std::cout << "FRAME BUF = " <<  m_frameBuff << " " << m_imageTexture << std::endl;

        m_menu.pre_draw_gl();

        if (m_camera) {
            //            glMatrixMode(GL_PROJECTION);  // Select The Projection Matrix
            //            glLoadIdentity();                // Reset The Projection Matrix
            //            glMatrixMode(GL_MODELVIEW);  // Select The Model View Matrix
            //            glLoadIdentity();               // Reset The Model View Matrix

            m_camera->renderCamera(getViewPort().x,getViewPort().y);
        }

        GLContext::getGlContext()->clear();
        GLContext::getGlContext()->draw(&m_display_flag);
        m_menu.post_draw_gl();

        glFlush();
        //        glBindTexture(GL_TEXTURE_2D, prev_tex);
        //        glBindFramebuffer(GL_FRAMEBUFFER, prev_frame);
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);


        ImTextureID id = (ImTextureID) ((long)m_imageTexture); // first cast as long to avoid warning
        ImGui::Image(id, ImGui::GetWindowSize(), ImVec2(0, 1), ImVec2(1, 0)); //Draw opengl texture

        ImGui::EndChild();

    }

    void setCamera(BaseCamera * c) { m_camera = c; }

    void setInteraction(BaseInteraction * c) { m_interaction = c; }

    BaseCamera * getCamera() { return m_camera; }

    BaseInteraction * getInteraction() { return m_interaction; }

    inline void mouseLeftPressed(int x, int y) {
        if(ImGui::IsKeyDown(ImGuiKey_LeftCtrl)||ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
            if (m_interaction)
                m_interaction->mouseLeftPressed(x,y);
        } else {
            if (m_camera)
                m_camera->mouseLeftPressed(x,y);
        }
    }

    void wheelEvent(double delta) {
        if(ImGui::IsKeyDown(ImGuiKey_LeftCtrl)||ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
            if (m_interaction)
                m_interaction->wheelEvent(delta,true);
        } else {
            if (m_camera)
                m_camera->wheelEvent(delta,false);
        }
    }

    void mouseRightPressed(int x, int y) {
        if(ImGui::IsKeyDown(ImGuiKey_LeftCtrl)||ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
            if (m_interaction)
                m_interaction->mouseRightPressed(x,y);
        } else {
            if (m_camera)
                m_camera->mouseRightPressed(x,y);
        }
    }

    void mouseLeftReleased() {
        if(ImGui::IsKeyDown(ImGuiKey_LeftCtrl)||ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
            if (m_interaction)
                m_interaction->mouseLeftReleased();
        } else {
            if (m_camera)
                m_camera->mouseLeftReleased();
        }
    }

    void mouseRightReleased() {
        if(ImGui::IsKeyDown(ImGuiKey_LeftCtrl)||ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
            if (m_interaction)
                m_interaction->mouseRightReleased();
        } else {
            if (m_camera)
                m_camera->mouseRightReleased();
        }
    }

    void mouseMoveEvent(int x, int y) {
        if(ImGui::IsKeyDown(ImGuiKey_LeftCtrl)||ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
            if (m_interaction)
                m_interaction->mouseMoveEvent(x,y);
        } else {
            if (m_camera)
                m_camera->mouseMoveEvent(x,y);
        }
    }

    const ImVec2 & getViewPort() { return m_viewportSize; }

    DisplayFlag & getDisplayFlag() { return m_display_flag; }

private:
    GLuint m_frameBuff;
    GLuint m_depthBuff;
    GLuint m_imageTexture;

    BaseCamera * m_camera;
    BaseInteraction * m_interaction;
    DisplayFlag m_display_flag;

    ImVec2 m_viewportSize;
};

class OpenGlViewer : public visual::BaseCustomGUI {
public:

    OpenGlViewer()
    : m_rendering_factor(1.0)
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
        m_menu.draw_menu();

        m_viewportTopLeft = ImGui::GetCursorScreenPos();        

        m_opengl.resizeViewport(ImGui::GetWindowSize() * m_rendering_factor);

        m_opengl.draw();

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

private:
    ImVec2 m_viewportTopLeft;
    double m_rendering_factor;

    GLRenderingFrame m_opengl;
    GLMenu m_menu;

    std::shared_ptr<BaseCamera> m_local_camera; //in cast the camera was created by the factory --> keep the pointer
    std::shared_ptr<BaseInteraction> m_local_interaction; //in cast the camera was created by the factory

};

}

