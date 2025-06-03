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


class SceneLights {
public:

    struct LighParams {
        LighParams(GLenum e)
        : lightnum(e)
        , use(false)
        , draw(false) {
            lightPosition[0] = -0.7f;
            lightPosition[1] = 0.3f;
            lightPosition[2] = 0.0f;
            lightPosition[3] = 1.0f;

            ambientLight[0] = 0.5f;
            ambientLight[1] = 0.5f;
            ambientLight[2] = 0.5f;
            ambientLight[3] = 1.0f;

            diffuseLight[0] = 0.9f;
            diffuseLight[1] = 0.9f;
            diffuseLight[2] = 0.9f;
            diffuseLight[3] = 1.0f;

            specular[0] = 1.0f;
            specular[1] = 1.0f;
            specular[2] = 1.0f;
            specular[3] = 1.0f;
        }

        Vec4f ambientLight;
        Vec4f diffuseLight;
        Vec4f specular;
        Vec3f lightPosition;
        GLenum lightnum;
        bool use;
        bool draw;


    };

    SceneLights()
    : m_lights{LighParams(GL_LIGHT0),
               LighParams(GL_LIGHT1),
               LighParams(GL_LIGHT2),
               LighParams(GL_LIGHT3),
               LighParams(GL_LIGHT4),
               LighParams(GL_LIGHT5),
               LighParams(GL_LIGHT6),
               LighParams(GL_LIGHT7)} {
    }

    const LighParams & getLights(unsigned i) const { return m_lights[i]; }

    LighParams & getLights(unsigned i) { return m_lights[i]; }

    void add_light() {
        for (unsigned i=0;i<8;i++) {
            if (! m_lights[i].use) {
                m_lights[i].use = true;
                return;
            }
        }
    }

    friend inline std::istream& operator >> ( std::istream& in, SceneLights & ) { return in; }

    friend inline std::ostream& operator << (std::ostream& out, const SceneLights &) { return out; }

private:
    LighParams m_lights[8];
};

class GLRenderingFrame : public core::ParamsContainer, public core::InternalDataOwner  {
public:

    Params<bool> d_show_axis;
    Params<bool> d_show_bbox;

    Params<Vec3f> d_backgroundColor;
    Params<std::string> d_resolution;

    Params<bool> d_GL_CULL_FACE;
    Params<bool> d_GL_NORMALIZE;
    Params<bool> d_GL_BLEND;
    Params<bool> d_GL_DEPTH_TEST;
    Params<bool> d_GL_COLOR_MATERIAL;
    Params<bool> d_GL_LINE_SMOOTH;
    Params<bool> d_GL_MULTISAMPLE;
    Params<bool> d_GL_LIGHT_MODEL_LOCAL_VIEWER;
    Params<bool> d_GL_LIGHT_MODEL_TWO_SIDE;
    Params<bool> d_GL_LIGHT_MODEL_AMBIENT;

    Params<Vec4f> d_lmodel_ambient;
    Params<float> d_lmodel_twoside;
    Params<float> d_lmodel_local;
//    Params<Vec4f> d_lmodel_specref;

    Params<SceneLights> d_scene_lights;

    GLRenderingFrame()
    : d_show_axis(initParams(&d_show_axis, false, "show_axis", "Display coordinate axes in the scene"))
    , d_show_bbox(initParams(&d_show_bbox, false, "show_bbox", "Display bounding boxes around scene objects"))

    , d_backgroundColor(initParams(&d_backgroundColor, Vec3f(0.2f, 0.2f, 0.2f), "backgroundColor", "Background color of the scene"))
    , d_resolution(initParams(&d_resolution, "resolution", "Rendering resolution (e.g. 1920x1080)"))

    , d_GL_CULL_FACE(initParams(&d_GL_CULL_FACE, false, "GL_CULL_FACE", "Enable back-face culling"))
    , d_GL_NORMALIZE(initParams(&d_GL_NORMALIZE, false, "GL_NORMALIZE", "Automatically normalize normal vectors"))
    , d_GL_BLEND(initParams(&d_GL_BLEND, false, "GL_BLEND", "Enable blending (for transparency)"))
    , d_GL_DEPTH_TEST(initParams(&d_GL_DEPTH_TEST, true, "GL_DEPTH_TEST", "Enable depth testing"))
    , d_GL_COLOR_MATERIAL(initParams(&d_GL_COLOR_MATERIAL, false, "GL_COLOR_MATERIAL", "Allow material colors to be set via glColor"))
    , d_GL_LINE_SMOOTH(initParams(&d_GL_LINE_SMOOTH, false, "GL_LINE_SMOOTH", "Enable anti-aliasing for lines"))
    , d_GL_MULTISAMPLE(initParams(&d_GL_MULTISAMPLE, false, "GL_MULTISAMPLE", "Enable multisampling for smoother rendering"))
    , d_GL_LIGHT_MODEL_LOCAL_VIEWER(initParams(&d_GL_LIGHT_MODEL_LOCAL_VIEWER, false, "GL_LIGHT_MODEL_LOCAL_VIEWER", "Use local viewer lighting model"))
    , d_GL_LIGHT_MODEL_TWO_SIDE(initParams(&d_GL_LIGHT_MODEL_TWO_SIDE, false, "GL_LIGHT_MODEL_TWO_SIDE", "Enable two-sided lighting"))
    , d_GL_LIGHT_MODEL_AMBIENT(initParams(&d_GL_LIGHT_MODEL_AMBIENT, false, "GL_LIGHT_MODEL_AMBIENT", "Enable global ambient lighting"))

    , d_lmodel_ambient(initParams(&d_lmodel_ambient, Vec4f(0.f, 0.f, 0.f, 1.f), "lmodel_ambient", "Global ambient light color"))
    , d_lmodel_twoside(initParams(&d_lmodel_twoside, 0.0f, "lmodel_twoside", "Whether to apply lighting to both sides of surfaces"))
    , d_lmodel_local(initParams(&d_lmodel_local, 0.0f, "lmodel_local", "Use local viewer model for specular reflection"))
//    , d_lmodel_specref(initParams(&d_lmodel_specref, Vec4f(1.f, 1.f, 1.f, 1.f), "lmodel_specref", "Global specular reflection color"))

    , d_scene_lights(initParams(&d_scene_lights, "scene_lights", "Lighting configuration for the scene"))
    , m_display_flag(this)
    {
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
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, screenSize.x, screenSize.y);
        glBindRenderbuffer(GL_RENDERBUFFER, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, m_depthBuff);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_depthBuff);
#else
        glGenTextures(1, &m_depthBuff);
        glBindTexture(GL_TEXTURE_2D, m_depthBuff);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, sz_x, sz_y, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_BYTE, NULL);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, m_depthBuff, 0);
#endif

        //restore
        //        glBindTexture(GL_TEXTURE_2D, prev_tex);
        //        glBindFramebuffer(GL_FRAMEBUFFER, prev_frame);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        //        glBindRenderbuffer(GL_RENDERBUFFER, 0);

        //        m_context_gl.setViewPort(screenSize.x,screenSize.y);

        m_viewportSize = Vec2d(sz_x,sz_y);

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

    const std::type_info& getTypeInfo() const override { return typeid(*this); }

    void activateGlOptions() {
//        glEnable(GL_LIGHT0);
//        glEnable(GL_LIGHT1);
//        glEnable(GL_LIGHT2);
//        glEnable(GL_LIGHT3);
//        glEnable(GL_LIGHT4);
//        glEnable(GL_LIGHT5);
//        glEnable(GL_LIGHT6);

        (d_GL_CULL_FACE.getValue()) ? glEnable(GL_CULL_FACE) : glDisable(GL_CULL_FACE);
        (d_GL_NORMALIZE.getValue()) ? glEnable(GL_NORMALIZE) : glDisable(GL_NORMALIZE);
        (d_GL_BLEND.getValue()) ? glEnable(GL_BLEND) : glDisable(GL_BLEND);
        (d_GL_DEPTH_TEST.getValue()) ? glEnable(GL_DEPTH_TEST) : glDisable(GL_DEPTH_TEST);
        (d_GL_COLOR_MATERIAL.getValue()) ? glEnable(GL_COLOR_MATERIAL) : glDisable(GL_COLOR_MATERIAL);
        (d_GL_LINE_SMOOTH.getValue()) ? glEnable(GL_LINE_SMOOTH) : glDisable(GL_LINE_SMOOTH);
        (d_GL_MULTISAMPLE.getValue()) ? glEnable(GL_MULTISAMPLE) : glDisable(GL_MULTISAMPLE);


//        glEnable(GL_DEPTH_TEST);
//        glEnable(GL_COLOR_MATERIAL);
//        glEnable(GL_LINE_SMOOTH);
//        glEnable(GL_MULTISAMPLE);
//        glEnable(GL_LIGHTING);

//        glDepthMask(GL_TRUE);
//        glDepthFunc(GL_LEQUAL);
//        glStencilFunc(GL_NOTEQUAL, 0x1, 0x1);
//        glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);

        // Enable color tracking
//        glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

        // All materials hereafter have full specular reflectivity with a high shine

        glShadeModel(GL_SMOOTH);

//        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glEnableClientState(GL_NORMAL_ARRAY);
        glEnableClientState(GL_INDEX_ARRAY);

//        glEnable(GL_LIGHT0);
//        glEnable(GL_NORMALIZE);
//        glEnable(GL_BLEND);
//        glEnable(GL_DEPTH_TEST);
//        glDepthMask(GL_TRUE);
//        glDepthFunc(GL_LEQUAL);

//        glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_FALSE);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

        // Set light model
        (d_GL_LIGHT_MODEL_LOCAL_VIEWER.getValue()) ? glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE) : glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_FALSE);
        (d_GL_LIGHT_MODEL_TWO_SIDE.getValue()) ? glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE) : glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_FALSE);
        if (d_GL_LIGHT_MODEL_AMBIENT.getValue()) {
            glLightModelfv(GL_LIGHT_MODEL_AMBIENT, d_lmodel_ambient.getValue().data());
//            glLightModelfv(GL_LIGHT_MODEL_SPECULAR_VECTOR_APPLE, d_lmodel_specref.getValue().data());
        } else {
            GLfloat black_ambient[] = {1.0f, 1.0f, 1.0f, 1.0f};
            glLightModelfv(GL_LIGHT_MODEL_AMBIENT, black_ambient);
        }
    }


    void drawLights() {
        glDisable(GL_LIGHTING);
        for (unsigned i=0;i<8;i++) {
            if (d_scene_lights.getValue().getLights(i).draw) {
                glPointSize(10.0);
                glColor4f(1.0f,0.0f,0.0f,1.0f);
                glBegin(GL_POINTS);
                glVertex3fv(d_scene_lights.getValue().getLights(i).lightPosition.data());
                glEnd();
            }
        }


//        if (d_GL_LIGHT.getValue()) {
//        glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
//        bool active_light = false;
        glEnable(GL_LIGHTING);
        for (unsigned i=0;i<8;i++) {
            auto light = d_scene_lights.getValue().getLights(i).lightnum;

            if (! d_scene_lights.getValue().getLights(i).use) {
                glDisable(light);
                continue;
            } else {
                glEnable(light);
            }

//            active_light = true;

            auto & specular = d_scene_lights.getValue().getLights(i).specular;
            auto & ambientLight = d_scene_lights.getValue().getLights(i).ambientLight;
            auto & diffuseLight = d_scene_lights.getValue().getLights(i).diffuseLight;
            auto & lightPosition = d_scene_lights.getValue().getLights(i).lightPosition;
    //         Setup 'light 0'
            glLightfv(light, GL_AMBIENT, ambientLight.data());
            glLightfv(light, GL_DIFFUSE, diffuseLight.data());
            glLightfv(light, GL_SPECULAR, specular.data());
            glLightfv(light, GL_POSITION, lightPosition.data());
        }

//        if (active_light)
//        else glDisable(GL_LIGHTING);
    }

    void drawDebug() {
        drawLights();

        glDisable(GL_LIGHTING);
//        for (unsigned i=0;i<8;i++) {
//            if (m_scene_lights.getLights(i).draw) {
//                glPointSize(10.0);
//                glColor4f(1.0f,0.0f,0.0f,1.0f);
//                glBegin(GL_POINTS);
//                glVertex3fv(m_scene_lights.getLights(i).lightPosition);
//                glEnd();
//            }
//        }

        if (d_show_axis.getValue()) {
            Vector3 center(0,0,0);
            Vector3 x(1,0,0);
            Vector3 y(0,1,0);
            Vector3 z(0,0,1);

            glLineWidth(4);
            glBegin(GL_LINES);

            glColor4f(1.0f,0.0f,0.0f,1.0f);
            glVertex3d(center[0],center[1],center[2]);
            glVertex3d(x[0],x[1],x[2]);

            glColor4f(0.0f,1.0f,0.0f,1.0f);
            glVertex3d(center[0],center[1],center[2]);
            glVertex3d(y[0],y[1],y[2]);

            glColor4f(0.0f,0.0f,1.0f,1.0f);
            glVertex3d(center[0],center[1],center[2]);
            glVertex3d(z[0],z[1],z[2]);

            glEnd();
        }


        if (d_show_bbox.getValue()) {
            glColor4f(1.0f,1.0f,1.0f,1.0f);
            glLineWidth(4);
            glBegin(GL_LINES);

            const auto & bbox = GLContext::getGlContext()->getBBox();

            glColor4f(0.0f,0.0f,1.0f,1.0f);
            glVertex3d(bbox.minBBox()[0],bbox.minBBox()[1],bbox.minBBox()[2]);
            glVertex3d(bbox.minBBox()[0],bbox.minBBox()[1],bbox.maxBBox()[2]);

            glColor4f(0.0f,1.0f,0.0f,1.0f);
            glVertex3d(bbox.minBBox()[0],bbox.minBBox()[1],bbox.minBBox()[2]);
            glVertex3d(bbox.minBBox()[0],bbox.maxBBox()[1],bbox.minBBox()[2]);

            glColor4f(1.0f,0.0f,0.0f,1.0f);
            glVertex3d(bbox.maxBBox()[0],bbox.minBBox()[1],bbox.minBBox()[2]);
            glVertex3d(bbox.minBBox()[0],bbox.minBBox()[1],bbox.minBBox()[2]);


            glColor4f(1.0f,1.0f,1.0f,1.0f);
            glVertex3d(bbox.maxBBox()[0],bbox.minBBox()[1],bbox.maxBBox()[2]);
            glVertex3d(bbox.maxBBox()[0],bbox.minBBox()[1],bbox.minBBox()[2]);

            glVertex3d(bbox.minBBox()[0],bbox.maxBBox()[1],bbox.minBBox()[2]);
            glVertex3d(bbox.minBBox()[0],bbox.maxBBox()[1],bbox.maxBBox()[2]);

            glVertex3d(bbox.maxBBox()[0],bbox.maxBBox()[1],bbox.maxBBox()[2]);
            glVertex3d(bbox.maxBBox()[0],bbox.maxBBox()[1],bbox.minBBox()[2]);


            glVertex3d(bbox.minBBox()[0],bbox.minBBox()[1],bbox.maxBBox()[2]);
            glVertex3d(bbox.maxBBox()[0],bbox.minBBox()[1],bbox.maxBBox()[2]);


            glVertex3d(bbox.minBBox()[0],bbox.maxBBox()[1],bbox.maxBBox()[2]);
            glVertex3d(bbox.maxBBox()[0],bbox.maxBBox()[1],bbox.maxBBox()[2]);

            glVertex3d(bbox.maxBBox()[0],bbox.maxBBox()[1],bbox.minBBox()[2]);
            glVertex3d(bbox.minBBox()[0],bbox.maxBBox()[1],bbox.minBBox()[2]);


            glVertex3d(bbox.maxBBox()[0],bbox.minBBox()[1],bbox.minBBox()[2]);
            glVertex3d(bbox.maxBBox()[0],bbox.maxBBox()[1],bbox.minBBox()[2]);

            glVertex3d(bbox.maxBBox()[0],bbox.minBBox()[1],bbox.maxBBox()[2]);
            glVertex3d(bbox.maxBBox()[0],bbox.maxBBox()[1],bbox.maxBBox()[2]);

            glVertex3d(bbox.minBBox()[0],bbox.minBBox()[1],bbox.maxBBox()[2]);
            glVertex3d(bbox.minBBox()[0],bbox.maxBBox()[1],bbox.maxBBox()[2]);


            glEnd();
        }
    }

    void preDraw(double sz_x,double sz_y) {
        if (! CanUseGlExtension( "GL_ARB_vertex_buffer_object" )) return;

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
        activateGlOptions();
    }

    void doDraw() {
        if (m_camera) {
            //            glMatrixMode(GL_PROJECTION);  // Select The Projection Matrix
            //            glLoadIdentity();                // Reset The Projection Matrix
            //            glMatrixMode(GL_MODELVIEW);  // Select The Model View Matrix
            //            glLoadIdentity();               // Reset The Model View Matrix

            m_camera->renderCamera(getViewPort()[0],getViewPort()[1]);
        }

        GLContext::getGlContext()->clear();
        GLContext::getGlContext()->draw(&m_display_flag);
    }


    void postDraw() {
        drawDebug();

        glFlush();
        //        glBindTexture(GL_TEXTURE_2D, prev_tex);
        //        glBindFramebuffer(GL_FRAMEBUFFER, prev_frame);
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);


        ImTextureID id = (ImTextureID) ((long)m_imageTexture); // first cast as long to avoid warning
        ImGui::Image(id, ImGui::GetWindowSize(), ImVec2(0, 1), ImVec2(1, 0)); //Draw opengl texture
    }

    void draw(double sz_x,double sz_y) {
        preDraw(sz_x,sz_y);
        doDraw();
        postDraw();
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

    const Vec2d & getViewPort() { return m_viewportSize; }

    DisplayFlag & getDisplayFlag() { return m_display_flag; }

private:
    GLuint m_frameBuff;
    GLuint m_depthBuff;
    GLuint m_imageTexture;

    BaseCamera * m_camera;
    BaseInteraction * m_interaction;
    DisplayFlag m_display_flag;

    Vec2d m_viewportSize;
};


}

