#pragma once

#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/visual/imgui.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/GLMenu.h>
#include <assist/gl/visual/SelectionOutline.h>
#include <limits>

//#define RENDER_BUFFER

namespace assist::gl {

class GLRenderingFrame : public core::ParamsContainer {
public:

    Params<Vec3f> d_backgroundColor;
    Params<std::string> d_resolution;

    GLRenderingFrame()
        : d_backgroundColor(_init(Vec3f(0.2f, 0.2f, 0.2f), "backgroundColor", "Background color of the scene"))
        , d_resolution(_init("resolution", "Rendering resolution (e.g. 1920x1080)"))
    {
        m_imageTexture = 0;
        m_frameBuff = 0;
        m_depthBuff = 0;

        m_rendering_factor = 1.0;

        m_interaction = NULL;
        m_camera = NULL;

        m_hovered = false;

        d_resolution.add_callback([this]() {
            if(d_resolution.getValue() == std::string("Full-size"))
                set_rendering_factor(1.0);
            else if (d_resolution.getValue() == std::string("Half-size"))
                set_rendering_factor(0.5);
            else
                set_rendering_factor(0.25);
        });

        m_visual_flags.get<GeneralFlags>();
    }

    double get_rendering_factor() { return m_rendering_factor; }


    virtual ~GLRenderingFrame()	{
        deleteBuffers();
    }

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

    void initVisual(double sz_x,double sz_y) {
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
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA ,  sz_x, sz_y, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_imageTexture, 0);

        // Set the list of draw buffers.
        GLenum DrawBuffers[1] = {GL_COLOR_ATTACHMENT0};
        glDrawBuffers(1, DrawBuffers); // "1" is the size of DrawBuffers

#ifdef RENDER_BUFFER
        //Allocate and bind renderbuffers to framebuffer's depth attachment:
        //allocate renderbuffer name:
        glGenRenderbuffers(1, &m_depthBuff);
        glBindRenderbuffer(GL_RENDERBUFFER, m_depthBuff);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, sz_x, sz_y);
        glBindRenderbuffer(GL_RENDERBUFFER, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, m_frameBuff);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_depthBuff);
#else
        glGenTextures(1, &m_depthBuff);
        glBindTexture(GL_TEXTURE_2D, m_depthBuff);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH24_STENCIL8, sz_x, sz_y, 0, GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8, NULL);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, m_depthBuff, 0);
#endif

        //restore
        //        glBindTexture(GL_TEXTURE_2D, prev_tex);
        //        glBindFramebuffer(GL_FRAMEBUFFER, prev_frame);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        //        glBindRenderbuffer(GL_RENDERBUFFER, 0);

        //        m_context_gl.setViewPort(screenSize.x,screenSize.y);

        m_viewportSize = Vec2d(sz_x,sz_y);

        if (m_camera) {
            m_camera->window_size_changed(sz_x,sz_y);
        }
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

    void preDraw(double sz_x,double sz_y) {
        //        ImGui::BeginChild("Render",ImVec2(0, 0), false, ImGuiWindowFlags_NoMove /* Don't move when mouse is dragged over the image, to allow camera motion */);
        //        GLint prev_tex;
        //        glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev_tex);

        //        GLint prev_frame;
        //        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prev_frame);

        if (m_viewportSize[0] != sz_x || m_viewportSize[1] != sz_y) {
            initVisual(sz_x,sz_y);
        }

        glBindFramebuffer(GL_FRAMEBUFFER, m_frameBuff);
        glBindTexture(GL_TEXTURE_2D, m_imageTexture);

        glViewport(0, 0, m_viewportSize[0],m_viewportSize[1]);

        // Poor filtering. Needed !
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);

        //        std::cout << "FRAME BUF = " <<  m_frameBuff << " " << m_imageTexture << std::endl;


        glClearColor(d_backgroundColor.getValue()[0],
                     d_backgroundColor.getValue()[1],
                     d_backgroundColor.getValue()[2],1);

        glStencilMask(0xff);
        glClearStencil(0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
        glClearDepth(1.0);

        // The outline mask is rebuilt during this single scene traversal.
        // It is captured immediately after each selected model is rendered.
        m_selectedMask.assign(
            size_t(int(m_viewportSize[0])) * size_t(int(m_viewportSize[1])), 0);

        m_visual_flags.get<GeneralFlags>()->activateGlOptions();
    }

    void doDraw() {
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        glEnable(GL_LIGHTING);

        m_visual_flags.get<GeneralFlags>()->preDraw();
        m_visual_flags.get<LightFlags>()->preDraw();

        if (m_camera) {
            m_camera->renderCamera(getViewPort()[0], getViewPort()[1]);
        }

        glGetDoublev(GL_PROJECTION_MATRIX, m_projection);
        glGetDoublev(GL_MODELVIEW_MATRIX, m_modelview);

        // One and only one scene traversal.
        m_pickModels.clear();
        m_visual_flags.pickModels = &m_pickModels;

        /*
         * When a selected model has just rendered, BaseVisualModel invokes
         * this callback before the following models are drawn.
         *
         * We read the stencil at that exact moment and keep only this model's
         * ID. Later models may overwrite the live stencil for picking, but
         * they can no longer punch holes into the already captured outline
         * mask.
         *
         * This is a readback only. It does NOT render the scene again.
         */
        m_visual_flags.captureSelectedMask = [this](GLuint selectedId) {
            captureSelectedMask(static_cast<GLubyte>(selectedId));
        };

        GLContext::getGlContext()->draw(&m_visual_flags);

        m_visual_flags.captureSelectedMask = {};
        m_visual_flags.pickModels = nullptr;

        // Preserve the final stencil IDs for pick().
        glStencilMask(0x00);
        glDisable(GL_STENCIL_TEST);
    }

    void postDraw() {
        std::vector<OutlineRun> outline;

        const int w = int(m_viewportSize[0]);
        const int h = int(m_viewportSize[1]);

        if (w > 0 && h > 0 && m_selectedMask.size() == size_t(w) * size_t(h)) {
            outline = selectionOutline(
                m_selectedMask, w, h,
                std::max(1, int(2 * m_rendering_factor)));
        }

        // Helpers/overlays rendered from here must not alter picking IDs.
        glStencilMask(0x00);
        glDisable(GL_STENCIL_TEST);

        m_visual_flags.get<GeneralFlags>()->postDraw(GLContext::getGlContext()->getBBox());
        m_visual_flags.get<LightFlags>()->postDraw();

        glFlush();
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        ImTextureID id = (ImTextureID) ((long)m_imageTexture);
        ImGui::Image(id, ImGui::GetWindowSize(), ImVec2(0, 1), ImVec2(1, 0));
        m_hovered = ImGui::IsItemHovered();
        const ImVec2 origin = ImGui::GetItemRectMin();
        const ImVec2 size = ImGui::GetItemRectSize();

        if (m_viewportSize[0] > 0 && m_viewportSize[1] > 0) {
            const float sx = size.x/m_viewportSize[0], sy = size.y/m_viewportSize[1];
            auto * dl = ImGui::GetWindowDrawList();
            for (const auto & run : outline) {
                ImVec2 a(origin.x+run.x*sx,
                         origin.y+(m_viewportSize[1]-run.y-1)*sy);
                dl->AddRectFilled(a,
                                  ImVec2(a.x+run.width*sx,a.y+sy),
                                  IM_COL32(255,220,0,255));
            }
        }

        if (m_hovered && ImGui::GetIO().KeyAlt &&
            ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            const auto mouse = ImGui::GetMousePos();
            pick((mouse.x-origin.x)*m_viewportSize[0]/size.x,
                 (size.y-(mouse.y-origin.y))*m_viewportSize[1]/size.y,
                 ImGui::GetIO().KeyShift);
        }
    }

    void pick(double x, double y, bool toggle) {
        if (m_viewportSize[0] <= 0 || m_viewportSize[1] <= 0)
            return;

        const int w = int(m_viewportSize[0]);
        const int h = int(m_viewportSize[1]);
        const GLint px = std::max(0, std::min(w - 1, int(x)));
        const GLint py = std::max(0, std::min(h - 1, int(y)));

        GLint oldFramebuffer = 0;
        GLint oldPackAlignment = 0;
        GLint oldPackBuffer = 0;
        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &oldFramebuffer);
        glGetIntegerv(GL_PACK_ALIGNMENT, &oldPackAlignment);
        glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING, &oldPackBuffer);

        glBindFramebuffer(GL_FRAMEBUFFER, m_frameBuff);
        glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
        glPixelStorei(GL_PACK_ALIGNMENT, 1);

        GLubyte modelId = 0;
        glReadPixels(px, py, 1, 1,
                     GL_STENCIL_INDEX, GL_UNSIGNED_BYTE, &modelId);

        glPixelStorei(GL_PACK_ALIGNMENT, oldPackAlignment);
        glBindBuffer(GL_PIXEL_PACK_BUFFER, oldPackBuffer);
        glBindFramebuffer(GL_FRAMEBUFFER, oldFramebuffer);

        BaseVisualModel * picked = nullptr;
        if (modelId > 0 && modelId <= m_pickModels.size()) {
            BaseVisualModel * candidate = m_pickModels[modelId - 1];
            if (candidate && !candidate->isEmpty())
                picked = candidate;
        }

        GLContext::getGlContext()->select(picked, toggle);
    }

    void captureSelectedMask(GLubyte selectedId) {
        if (selectedId == 0)
            return;

        const int w = int(m_viewportSize[0]);
        const int h = int(m_viewportSize[1]);
        if (w <= 0 || h <= 0)
            return;

        const size_t count = size_t(w) * size_t(h);
        if (m_selectedMask.size() != count)
            m_selectedMask.assign(count, 0);

        m_stencilReadback.resize(count);

        glPushClientAttrib(GL_CLIENT_PIXEL_STORE_BIT);

        GLint oldPackBuffer = 0;
        glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING, &oldPackBuffer);
        glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);

        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glPixelStorei(GL_PACK_ROW_LENGTH, 0);
        glPixelStorei(GL_PACK_SKIP_ROWS, 0);
        glPixelStorei(GL_PACK_SKIP_PIXELS, 0);

        glReadPixels(
            0, 0, w, h,
            GL_STENCIL_INDEX, GL_UNSIGNED_BYTE,
            m_stencilReadback.data());

        glBindBuffer(GL_PIXEL_PACK_BUFFER, oldPackBuffer);
        glPopClientAttrib();

        // OR allows Shift/multiple selection and opaque+transparent portions.
        for (size_t i = 0; i < count; ++i) {
            if (m_stencilReadback[i] == selectedId)
                m_selectedMask[i] = 1;
        }
    }

    void draw(double sz_x,double sz_y) {
        if (! CanUseGlExtension( "GL_ARB_vertex_buffer_object" )) return;

        glPushAttrib(GL_ALL_ATTRIB_BITS);
        preDraw(sz_x,sz_y);
        doDraw();
        postDraw();
        glPopAttrib();
    }

    void setCamera(BaseCamera * c) { m_camera = c; }

    void setInteraction(BaseInteraction * c) { m_interaction = c; }

    BaseCamera * getCamera() { return m_camera; }

    BaseInteraction * getInteraction() { return m_interaction; }

    inline void mouseLeftPressed(int x, int y) {
        if (!m_hovered) return;

        if(ImGui::IsKeyDown(ImGuiKey_LeftCtrl)||ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
            if (m_interaction)
                m_interaction->mouseLeftPressed(x,y);
        } else {
            if (m_camera)
                m_camera->mouseLeftPressed(x,y);
        }
    }

    void wheelEvent(double delta) {
        if (!m_hovered) return;

        if(ImGui::IsKeyDown(ImGuiKey_LeftCtrl)||ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
            if (m_interaction)
                m_interaction->wheelEvent(delta,true);
        } else {
            if (m_camera)
                m_camera->wheelEvent(delta,false);
        }
    }

    void mouseRightPressed(int x, int y) {
        if (!m_hovered) return;

        if(ImGui::IsKeyDown(ImGuiKey_LeftCtrl)||ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
            if (m_interaction)
                m_interaction->mouseRightPressed(x,y);
        } else {
            if (m_camera)
                m_camera->mouseRightPressed(x,y);
        }
    }

    void mouseMiddlePressed(int x, int y) {
        if (!m_hovered) return;

        if(ImGui::IsKeyDown(ImGuiKey_LeftCtrl)||ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
            if (m_interaction)
                m_interaction->mouseMiddlePressed(x,y);
        } else {
            if (m_camera)
                m_camera->mouseMiddlePressed(x,y);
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

    void mouseMiddleReleased() {
        if(ImGui::IsKeyDown(ImGuiKey_LeftCtrl)||ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
            if (m_interaction)
                m_interaction->mouseMiddleReleased();
        } else {
            if (m_camera)
                m_camera->mouseMiddleReleased();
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

    const Vec2d & getViewPort() { return m_viewportSize; }

    VisualFlags * getVisualFlags() { return &m_visual_flags; }

private:
    GLdouble m_projection[16] = {}, m_modelview[16] = {};
    GLuint m_frameBuff;
    GLuint m_depthBuff;
    GLuint m_imageTexture;
    VisualFlags m_visual_flags;

    // Stable mapping for the stencil IDs generated during the last draw.
    std::vector<BaseVisualModel *> m_pickModels;

    // Outline mask captured at the exact moment selected models are rendered.
    // This is independent from the final stencil used by pick().
    std::vector<unsigned char> m_selectedMask;
    std::vector<unsigned char> m_stencilReadback;

    BaseCamera * m_camera;
    BaseInteraction * m_interaction;

    Vec2d m_viewportSize;

    bool m_hovered;

    double m_rendering_factor;

    void set_rendering_factor(double d) { m_rendering_factor = d; }
};


}

