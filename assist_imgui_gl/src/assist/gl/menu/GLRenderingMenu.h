#pragma once

#include <assist/core/helper/BackTrace.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/visual/Utils.h>
#include <assist/gl/visual/VisualModel.h>
#include <assist/gl/GLRenderingFrame.h>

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

    LighParams & getLights(unsigned i) { return m_lights[i]; }

    void add_light() {
        for (unsigned i=0;i<8;i++) {
            if (! m_lights[i].use) {
                m_lights[i].use = true;
                return;
            }
        }
    }

    LighParams m_lights[8];


};

class GLMainMenu : public BaseMenuGL {
private:
    std::vector<std::string> m_screenSizes; //must be defined before becose it's used in list option creation


public:

//    core::Params<Vec3f> d_backgroundColor;
//    core::Params<core::ListOption<std::string> > d_renderingSize;

    GLMainMenu()
//    : m_screenSizes({"Full-size", "Half-size", "Minimum-size"})
//    , d_backgroundColor(initParams(&d_backgroundColor,Vec3f(0.2,0.2,0.2),"backgroundColor","camera"))
//    , d_renderingSize(initParams(&d_renderingSize,core::ListOption<std::string>(&m_screenSizes),"renderingSize","camera"))
    : m_show_axis(false)
    , m_show_bbox(false)
    {
        m_backgroundColor = Vec3f(0.2,0.2,0.2);

        m_GL_CULL_FACE = false;
        m_GL_NORMALIZE = false;
        m_GL_BLEND = false;
        m_GL_DEPTH_TEST = true;
        m_GL_COLOR_MATERIAL = false;
        m_GL_LINE_SMOOTH = false;
        m_GL_MULTISAMPLE = false;
        m_GL_LIGHT_MODEL_LOCAL_VIEWER = false;
        m_GL_LIGHT_MODEL_TWO_SIDE = false;
        m_GL_LIGHT_MODEL_AMBIENT = false;

        m_lmodel_ambient = Vec4f(0,0,0,1);
        m_lmodel_twoside = 0.0f;
        m_lmodel_local = 0.0f;
        m_lmodel_specref = Vec4f(1,1,1,1);
    }

//    void init(GLRenderingFrame * frame) {
//        frame->setBackground(d_backgroundColor.getValue());
//    }

    const char * name() const override { return "Rendering"; }

    void pre_draw_gl() {
        glClearColor(m_backgroundColor[0],m_backgroundColor[1],m_backgroundColor[2],1);
        activateGlOptions();
        drawDebug();
    }
    void draw_menu() override {
        Vec3f & back = m_backgroundColor;
        ImGui::ColorEdit3("Background color", back.data(),ImGuiColorEditFlags_NoInputs);

        std::vector<std::string> screenSizes = {"Full-size", "Half-size", "Minimum-size"};

        unsigned item_current_idx_resolution = 0;
        for (unsigned i=0;i<screenSizes.size();i++) {
            if (screenSizes[i] == m_resolution)
                item_current_idx_resolution = i;
        }

        ImGui::PushItemWidth(ImGui::CalcTextSize("Minimum-size").x * 1.5);
        if (visual::comboSelection(screenSizes,item_current_idx_resolution,std::string("Render size"))) {
            if (screenSizes[item_current_idx_resolution] != m_resolution) {
                m_resolution = screenSizes[item_current_idx_resolution];

                if(m_resolution == std::string("Full-size"))
                    getGLRenderingFrame()->set_rendering_factor(1.0);
                else if (m_resolution == std::string("Half-size"))
                    getGLRenderingFrame()->set_rendering_factor(0.5);
                else
                    getGLRenderingFrame()->set_rendering_factor(0.25);
            }
        }
        ImGui::PopItemWidth();

        ImGui::Separator();

        assist::gl::BoundingBox bbox = GLContext::getGlContext()->getBBox();


        ImGui::Separator();
        ImGui::Text("Scene BBox:");

        ImGui::Text("%f %f %f", bbox.minBBox()[0],
                                bbox.minBBox()[1],
                                bbox.minBBox()[2]);
        ImGui::Text("%f %f %f", bbox.maxBBox()[0],
                                bbox.maxBBox()[1],
                                bbox.maxBBox()[2]);

        ImGui::Separator();
        ImGui::Checkbox("Show axis",&m_show_axis);

        ImGui::SameLine();
        ImGui::Checkbox("Show bbox",&m_show_bbox);

        auto context = GLContext::getGlContext();

        ImGui::Separator();


        if (ImGui::TreeNode("Rendering")) {

            ImGui::Checkbox("##AmbientSelect",&m_GL_LIGHT_MODEL_AMBIENT);
            ImGui::SameLine();
            ImGui::ColorEdit3("Ambient", m_lmodel_ambient.data(), ImGuiColorEditFlags_NoInputs);
            ImGui::Checkbox("LIGHT_MODEL_TWO_SIDE",&m_GL_LIGHT_MODEL_TWO_SIDE);
            ImGui::Checkbox("GL_LIGHT_MODEL_LOCAL_VIEWER",&m_GL_LIGHT_MODEL_LOCAL_VIEWER);

            ImGui::Checkbox("GL_CULL_FACE",&m_GL_CULL_FACE);
            ImGui::Checkbox("GL_NORMALIZE",&m_GL_NORMALIZE);
            ImGui::Checkbox("GL_BLEND",&m_GL_BLEND);
            ImGui::Checkbox("GL_DEPTH_TEST",&m_GL_DEPTH_TEST);
            ImGui::Checkbox("GL_COLOR_MATERIAL",&m_GL_COLOR_MATERIAL);
            ImGui::Checkbox("GL_LINE_SMOOTH",&m_GL_LINE_SMOOTH);
            ImGui::Checkbox("GL_MULTISAMPLE",&m_GL_MULTISAMPLE);

            ImGui::TreePop();
        }

        if (ImGui::TreeNode("Light")) {



    //            ImGui::SameLine();
    //            ImGui::ColorEdit3("Spec", context->getSceneLights().m_specref, ImGuiColorEditFlags_NoInputs);
    //            ImGui::SliderFloat("Twoside", & context->getSceneLights().m_lmodel_twoside[0],0,1);
    //            ImGui::SliderFloat("Local", & context->getSceneLights().m_lmodel_local[0],0,1);


//        ImGui::Text("Light:");
//        ImGui::SameLine();
            if (ImGui::Button("Add")) {
                getSceneLights().add_light();
            }



            for (unsigned i=0;i<8;i++) {
                if (! getSceneLights().getLights(i).use) continue;

                ImGui::PushID(getSceneLights().getLights(i).lightPosition.data());
                auto & pos = getSceneLights().getLights(i).lightPosition;
                auto & draw = getSceneLights().getLights(i).draw;
                auto & ambientLight = getSceneLights().getLights(i).ambientLight;
                auto & diffuseLight = getSceneLights().getLights(i).diffuseLight;
                auto & specular = getSceneLights().getLights(i).specular;

                std::stringstream ss("Light ");
                ss<<"Light " << i << " :";

                if(ImGui::Button("[x]")) {
                    getSceneLights().getLights(i).use = false;
                }
                ImGui::SameLine();
                ImGui::Checkbox(ss.str().c_str(),&draw);

                auto & bbox = context->getBBox();

                ImGui::Indent();
                ImGui::SliderFloat("X", &pos[0], bbox.minBBox()[0] * 2, bbox.maxBBox()[0] * 2);
                ImGui::SliderFloat("Y", &pos[1], bbox.minBBox()[1] * 2, bbox.maxBBox()[1] * 2);
                ImGui::SliderFloat("Z", &pos[2], bbox.minBBox()[2] * 2, bbox.maxBBox()[2] * 2);

                ImGui::ColorEdit3("Ambient", ambientLight.data(), ImGuiColorEditFlags_NoInputs);
                ImGui::ColorEdit3("Diffuse", diffuseLight.data(), ImGuiColorEditFlags_NoInputs);
                ImGui::ColorEdit3("Specular", specular.data(), ImGuiColorEditFlags_NoInputs);

                ImGui::Unindent();

                ImGui::PopID();
            }
            ImGui::TreePop();
        }
    }

    void activateGlOptions() {
//        glEnable(GL_LIGHT0);
//        glEnable(GL_LIGHT1);
//        glEnable(GL_LIGHT2);
//        glEnable(GL_LIGHT3);
//        glEnable(GL_LIGHT4);
//        glEnable(GL_LIGHT5);
//        glEnable(GL_LIGHT6);

        (m_GL_CULL_FACE) ? glEnable(GL_CULL_FACE) : glDisable(GL_CULL_FACE);
        (m_GL_NORMALIZE) ? glEnable(GL_NORMALIZE) : glDisable(GL_NORMALIZE);
        (m_GL_BLEND) ? glEnable(GL_BLEND) : glDisable(GL_BLEND);
        (m_GL_DEPTH_TEST) ? glEnable(GL_DEPTH_TEST) : glDisable(GL_DEPTH_TEST);
        (m_GL_COLOR_MATERIAL) ? glEnable(GL_COLOR_MATERIAL) : glDisable(GL_COLOR_MATERIAL);
        (m_GL_LINE_SMOOTH) ? glEnable(GL_LINE_SMOOTH) : glDisable(GL_LINE_SMOOTH);
        (m_GL_MULTISAMPLE) ? glEnable(GL_MULTISAMPLE) : glDisable(GL_MULTISAMPLE);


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
        (m_GL_LIGHT_MODEL_LOCAL_VIEWER) ? glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE) : glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_FALSE);
        (m_GL_LIGHT_MODEL_TWO_SIDE) ? glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE) : glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_FALSE);
        if (m_GL_LIGHT_MODEL_AMBIENT) {
            glLightModelfv(GL_LIGHT_MODEL_AMBIENT, m_lmodel_ambient.data());
            glLightModelfv(GL_LIGHT_MODEL_SPECULAR_VECTOR_APPLE, m_lmodel_specref.data());
        }
    }


    void drawLights() {
        glDisable(GL_LIGHTING);
        for (unsigned i=0;i<8;i++) {
            if (m_scene_lights.getLights(i).draw) {
                glPointSize(10.0);
                glColor4f(1.0f,0.0f,0.0f,1.0f);
                glBegin(GL_POINTS);
                glVertex3fv(m_scene_lights.getLights(i).lightPosition.data());
                glEnd();
            }
        }


//        glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
        bool active_light = false;
        for (unsigned i=0;i<8;i++) {
            auto light = m_scene_lights.getLights(i).lightnum;

            if (! m_scene_lights.getLights(i).use) {
                glDisable(light);
                continue;
            }

            active_light = true;

            auto & specular = m_scene_lights.getLights(i).specular;
            auto & ambientLight = m_scene_lights.getLights(i).ambientLight;
            auto & diffuseLight = m_scene_lights.getLights(i).diffuseLight;
            auto & lightPosition = m_scene_lights.getLights(i).lightPosition;
    //         Setup 'light 0'
            glEnable(light);
            glLightfv(light, GL_AMBIENT, ambientLight.data());
            glLightfv(light, GL_DIFFUSE, diffuseLight.data());
            glLightfv(light, GL_SPECULAR, specular.data());
            glLightfv(light, GL_POSITION, lightPosition.data());
        }

        if (active_light) glEnable(GL_LIGHTING);
        else glDisable(GL_LIGHTING);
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

        if (m_show_axis) {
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


        if (m_show_bbox) {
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

    SceneLights & getSceneLights() { return m_scene_lights; }


    void loadFromXml(core::helper::TreeElement::SPtr rendering_menu) override {
        rendering_menu->getAttribute("GL_CULL_FACE",m_GL_CULL_FACE);
        rendering_menu->getAttribute("GL_NORMALIZE",m_GL_NORMALIZE);
        rendering_menu->getAttribute("GL_BLEND",m_GL_BLEND);
        rendering_menu->getAttribute("GL_DEPTH_TEST",m_GL_DEPTH_TEST);
        rendering_menu->getAttribute("GL_COLOR_MATERIAL",m_GL_COLOR_MATERIAL);
        rendering_menu->getAttribute("GL_LINE_SMOOTH",m_GL_LINE_SMOOTH);
        rendering_menu->getAttribute("GL_MULTISAMPLE",m_GL_MULTISAMPLE);
        rendering_menu->getAttribute("GL_LIGHT_MODEL_LOCAL_VIEWER",m_GL_LIGHT_MODEL_LOCAL_VIEWER);
        rendering_menu->getAttribute("GL_LIGHT_MODEL_TWO_SIDE",m_GL_LIGHT_MODEL_TWO_SIDE);
        rendering_menu->getAttribute("GL_LIGHT_MODEL_AMBIENT",m_GL_LIGHT_MODEL_AMBIENT);
        rendering_menu->getAttribute("lmodel_ambient",m_lmodel_ambient);
        rendering_menu->getAttribute("lmodel_twoside",m_lmodel_twoside);
        rendering_menu->getAttribute("lmodel_local",m_lmodel_local);
        rendering_menu->getAttribute("lmodel_specref",m_lmodel_specref);

        rendering_menu->getAttribute("backgroundColor",m_backgroundColor);
        rendering_menu->getAttribute("resolution",m_resolution);

        rendering_menu->getAttribute("show_axis",m_show_axis);
        rendering_menu->getAttribute("show_bbox",m_show_bbox);

        for (unsigned i=0;i<rendering_menu->childs().size();i++) {
            if (rendering_menu->childs()[i]->Value() == "Light") {
                int num = -1;
                rendering_menu->childs()[i]->getAttribute("num",num);

                if (num <0 || num>=8) continue;

                auto & light = m_scene_lights.getLights(num);

                light.use = true;
                rendering_menu->childs()[i]->getAttribute("ambient",light.ambientLight);
                rendering_menu->childs()[i]->getAttribute("diffuseLight",light.diffuseLight);
                rendering_menu->childs()[i]->getAttribute("specular",light.specular);
                rendering_menu->childs()[i]->getAttribute("lightPosition",light.lightPosition);
                rendering_menu->childs()[i]->getAttribute("draw",light.draw);
            }
        }
    }

    void saveToXml(core::helper::TreeElement::SPtr menu) override {
        auto rendering_menu = core::helper::TreeElement::create(className());

        rendering_menu->setAttribute("GL_CULL_FACE",m_GL_CULL_FACE);
        rendering_menu->setAttribute("GL_NORMALIZE",m_GL_NORMALIZE);
        rendering_menu->setAttribute("GL_BLEND",m_GL_BLEND);
        rendering_menu->setAttribute("GL_DEPTH_TEST",m_GL_DEPTH_TEST);
        rendering_menu->setAttribute("GL_COLOR_MATERIAL",m_GL_COLOR_MATERIAL);
        rendering_menu->setAttribute("GL_LINE_SMOOTH",m_GL_LINE_SMOOTH);
        rendering_menu->setAttribute("GL_MULTISAMPLE",m_GL_MULTISAMPLE);
        rendering_menu->setAttribute("GL_LIGHT_MODEL_LOCAL_VIEWER",m_GL_LIGHT_MODEL_LOCAL_VIEWER);
        rendering_menu->setAttribute("GL_LIGHT_MODEL_TWO_SIDE",m_GL_LIGHT_MODEL_TWO_SIDE);
        rendering_menu->setAttribute("GL_LIGHT_MODEL_AMBIENT",m_GL_LIGHT_MODEL_AMBIENT);
        rendering_menu->setAttribute("lmodel_ambient",m_lmodel_ambient);
        rendering_menu->setAttribute("lmodel_twoside",m_lmodel_twoside);
        rendering_menu->setAttribute("lmodel_local",m_lmodel_local);
        rendering_menu->setAttribute("lmodel_specref",m_lmodel_specref);

        rendering_menu->setAttribute("backgroundColor",m_backgroundColor);
        rendering_menu->setAttribute("resolution",m_resolution);

        rendering_menu->setAttribute("show_axis",m_show_axis);
        rendering_menu->setAttribute("show_bbox",m_show_bbox);

        for (unsigned i=0;i<8;i++) {
            if (! m_scene_lights.getLights(i).use) continue;

            auto & light = m_scene_lights.getLights(i);

            auto light_xml = core::helper::TreeElement::create("Light");

            light_xml->setAttribute("num",i);
            light_xml->setAttribute("ambient",light.ambientLight);
            light_xml->setAttribute("diffuseLight",light.diffuseLight);
            light_xml->setAttribute("specular",light.specular);
            light_xml->setAttribute("lightPosition",light.lightPosition);
            light_xml->setAttribute("draw",light.draw);

            rendering_menu->insertEndChild(light_xml);
        }

        menu->insertEndChild(rendering_menu);
    }

private:
    bool m_show_axis;
    bool m_show_bbox;

    Vec3f m_backgroundColor;
    std::string m_resolution;

    bool m_GL_CULL_FACE;
    bool m_GL_NORMALIZE;
    bool m_GL_BLEND;
    bool m_GL_DEPTH_TEST;
    bool m_GL_COLOR_MATERIAL;
    bool m_GL_LINE_SMOOTH;
    bool m_GL_MULTISAMPLE;
    bool m_GL_LIGHT_MODEL_LOCAL_VIEWER;
    bool m_GL_LIGHT_MODEL_TWO_SIDE;
    bool m_GL_LIGHT_MODEL_AMBIENT;

    Vec4f m_lmodel_ambient;
    float m_lmodel_twoside;
    float m_lmodel_local;
    Vec4f m_lmodel_specref;

    SceneLights m_scene_lights;
};

}
