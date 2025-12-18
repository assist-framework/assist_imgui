#include <assist/gl/menu/GLRenderingMenu.h>
#include <assist/gl/GLMenu.h>

namespace assist::gl {

int GLMenuInt = GLMenu::addMenu<GLMainMenu>(0);



void menu_general(gl::GeneralFlags * flag) {
    auto show_axis = flag->d_show_axis.getValue();
    if (ImGui::Checkbox("Show axis", &show_axis)) {
        flag->d_show_axis.setValue(show_axis);
    }

    // ImGui::SameLine();

    auto show_bbox = flag->d_show_bbox.getValue();
    if (ImGui::Checkbox("Show bbox", &show_bbox)) {
        flag->d_show_bbox.setValue(show_bbox);
    }

    ImGui::Separator();

    auto gl_cull_face = flag->d_GL_CULL_FACE.getValue();
    if (ImGui::Checkbox("GL_CULL_FACE", &gl_cull_face)) {
        flag->d_GL_CULL_FACE.setValue(gl_cull_face);
    }

    auto gl_blend = flag->d_GL_BLEND.getValue();
    if (ImGui::Checkbox("GL_BLEND", &gl_blend)) {
        flag->d_GL_BLEND.setValue(gl_blend);
    }

    auto gl_depth_test = flag->d_GL_DEPTH_TEST.getValue();
    if (ImGui::Checkbox("GL_DEPTH_TEST", &gl_depth_test)) {
        flag->d_GL_DEPTH_TEST.setValue(gl_depth_test);
    }

    auto gl_line_smooth = flag->d_GL_LINE_SMOOTH.getValue();
    if (ImGui::Checkbox("GL_LINE_SMOOTH", &gl_line_smooth)) {
        flag->d_GL_LINE_SMOOTH.setValue(gl_line_smooth);
    }

    auto gl_multisample = flag->d_GL_MULTISAMPLE.getValue();
    if (ImGui::Checkbox("GL_MULTISAMPLE", &gl_multisample)) {
        flag->d_GL_MULTISAMPLE.setValue(gl_multisample);
    }


    auto gl_wireframe = flag->d_WIREFRAME.getValue();
    if (ImGui::Checkbox("GL_WIREFRAME", &gl_wireframe)) {
        flag->d_WIREFRAME.setValue(gl_wireframe);
    }
    //        if (ImGui::TreeNode("Rendering")) {

    auto gl_normalize = flag->d_GL_NORMALIZE.getValue();
    if (ImGui::Checkbox("GL_NORMALIZE", &gl_normalize)) {
        flag->d_GL_NORMALIZE.setValue(gl_normalize);
    }

    auto gl_color_material = flag->d_GL_COLOR_MATERIAL.getValue();
    if (ImGui::Checkbox("GL_COLOR_MATERIAL", &gl_color_material)) {
        flag->d_GL_COLOR_MATERIAL.setValue(gl_color_material);
    }


}

void menu_ligh(gl::LightFlags * flag) {
        // ImGui::Indent();

        auto lmodel_ambient = flag->d_lmodel_ambient.getValue();
        if (ImGui::ColorEdit4("Ambient", lmodel_ambient.data(), ImGuiColorEditFlags_NoInputs)) {
            flag->d_lmodel_ambient.setValue(lmodel_ambient);
        }

        auto gl_light_model_two_side = flag->d_GL_LIGHT_MODEL_TWO_SIDE.getValue();
        if (ImGui::Checkbox("LIGHT_MODEL_TWO_SIDE", &gl_light_model_two_side)) {
            flag->d_GL_LIGHT_MODEL_TWO_SIDE.setValue(gl_light_model_two_side);
        }

        auto gl_light_model_local_viewer = flag->d_GL_LIGHT_MODEL_LOCAL_VIEWER.getValue();
        if (ImGui::Checkbox("GL_LIGHT_MODEL_LOCAL_VIEWER", &gl_light_model_local_viewer)) {
            flag->d_GL_LIGHT_MODEL_LOCAL_VIEWER.setValue(gl_light_model_local_viewer);
        }

        if (ImGui::TreeNode("Light")) {

    //            ImGui::SameLine();
    //            ImGui::ColorEdit3("Spec", context->getSceneLights().m_specref, ImGuiColorEditFlags_NoInputs);
    //            ImGui::SliderFloat("Twoside", & context->getSceneLights().m_lmodel_twoside[0],0,1);
    //            ImGui::SliderFloat("Local", & context->getSceneLights().m_lmodel_local[0],0,1);


//        ImGui::Text("Light:");
//        ImGui::SameLine();
            if (ImGui::Button("Add")) {
                flag->d_scene_lights.beginEdit().add_light();
                flag->d_scene_lights.endEdit();
            }

            for (unsigned i=0;i<8;i++) {
                const gl::LightFlags::SceneLights::LighParams & light = flag->d_scene_lights.getValue().getLights(i);
                if (! light.use) continue;

                ImGui::PushID(light.lightPosition.data());
                auto pos = light.lightPosition;
                auto draw = light.draw;
                auto ambientLight = light.ambientLight;
                auto diffuseLight = light.diffuseLight;
                auto specular = light.specular;
                auto attenuation = light.attenuation;

                std::stringstream ss("Light ");
                ss<<"Light " << i << " :";

                if(ImGui::Button("[x]")) {
                    flag->d_scene_lights.beginEdit().getLights(i).use = false;;
                    flag->d_scene_lights.endEdit();
                }


                bool directional = flag->d_scene_lights.getValue().getLights(i).lightPosition[3] == 1.0;

                if (!directional) {
                    ImGui::SameLine();
                    if (ImGui::Checkbox(ss.str().c_str(),&draw)) {
                        flag->d_scene_lights.beginEdit().getLights(i).draw = draw;
                        flag->d_scene_lights.endEdit();
                    }
                }

                const auto & bbox = GLContext::getGlContext()->getBBox();

                ImGui::Indent();

                if (ImGui::Checkbox("Directional", &directional)) {
                    if (directional) {
                        flag->d_scene_lights.beginEdit().getLights(i).lightPosition[3] = 1.0;
                        flag->d_scene_lights.beginEdit().getLights(i).draw = false;
                        flag->d_scene_lights.endEdit();
                    } else {
                        flag->d_scene_lights.beginEdit().getLights(i).lightPosition[3] = 0.0;
                        flag->d_scene_lights.beginEdit().getLights(i).draw = false;
                        flag->d_scene_lights.endEdit();
                    }
                }

                if (directional) {
                    float x = flag->d_scene_lights.getValue().getLights(i).lightPosition[0];
                    float y = flag->d_scene_lights.getValue().getLights(i).lightPosition[1];
                    float z = flag->d_scene_lights.getValue().getLights(i).lightPosition[2];

                    if (ImGui::InputFloat("X", &x)) {
                        flag->d_scene_lights.beginEdit().getLights(i).lightPosition[0] = x;
                        flag->d_scene_lights.endEdit();
                    }
                    if (ImGui::InputFloat("Y", &y)) {
                        flag->d_scene_lights.beginEdit().getLights(i).lightPosition[1] = y;
                        flag->d_scene_lights.endEdit();
                    }
                    if (ImGui::InputFloat("Z", &z)) {
                        flag->d_scene_lights.beginEdit().getLights(i).lightPosition[2] = z;
                        flag->d_scene_lights.endEdit();
                    }

                } else {
                    if (ImGui::SliderFloat("X", &pos[0], bbox.minBBox()[0] * 2, bbox.maxBBox()[0] * 2)) {
                        flag->d_scene_lights.beginEdit().getLights(i).lightPosition[0] = pos[0];
                        flag->d_scene_lights.endEdit();
                    }
                    if (ImGui::SliderFloat("Y", &pos[1], bbox.minBBox()[1] * 2, bbox.maxBBox()[1] * 2)) {
                        flag->d_scene_lights.beginEdit().getLights(i).lightPosition[1] = pos[1];
                        flag->d_scene_lights.endEdit();
                    }
                    if (ImGui::SliderFloat("Z", &pos[2], bbox.minBBox()[2] * 2, bbox.maxBBox()[2] * 2)) {
                        flag->d_scene_lights.beginEdit().getLights(i).lightPosition[2] = pos[2];
                        flag->d_scene_lights.endEdit();
                    }
                }

                if (ImGui::ColorEdit4("Ambient", ambientLight.data(), ImGuiColorEditFlags_NoInputs)) {
                    flag->d_scene_lights.beginEdit().getLights(i).ambientLight = ambientLight;
                    flag->d_scene_lights.endEdit();
                }
                if (ImGui::ColorEdit4("Diffuse", diffuseLight.data(), ImGuiColorEditFlags_NoInputs)) {
                    flag->d_scene_lights.beginEdit().getLights(i).diffuseLight = diffuseLight;
                    flag->d_scene_lights.endEdit();
                }
                if (ImGui::ColorEdit4("Specular", specular.data(), ImGuiColorEditFlags_NoInputs)) {
                    flag->d_scene_lights.beginEdit().getLights(i).specular = specular;
                    flag->d_scene_lights.endEdit();
                }
                if (ImGui::InputFloat("Atenuation", &attenuation)) {
                    flag->d_scene_lights.beginEdit().getLights(i).attenuation = attenuation;
                    flag->d_scene_lights.endEdit();
                }

                ImGui::Unindent();

                ImGui::PopID();
            }
            ImGui::TreePop();
        }

        // ImGui::Unindent();
    // }

    // ImGui::TreePop();
}


static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    GLMainMenuFactory::add<gl::GeneralFlags>(&menu_general);
    GLMainMenuFactory::add<gl::LightFlags >(&menu_ligh);
}

}
