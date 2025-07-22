#pragma once

#include <assist/core/helper/BackTrace.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/visual/Utils.h>
#include <assist/gl/visual/VisualModel.h>
#include <assist/gl/OpenGlViewer.h>

namespace assist::gl {



class GLMainMenu : public BaseMenuGL {
public:
    GLMainMenu()
    {}

    const char * name() const override { return "Rendering"; }

    void draw_menu() override {
        auto * frame = getGLViewer()->getFrame();

        Vec3f back = frame->d_backgroundColor.getValue();
        if (ImGui::ColorEdit3("Background color", back.data(),ImGuiColorEditFlags_NoInputs)) {
            frame->d_backgroundColor.setValue(back);
        }

        std::vector<std::string> screenSizes = {"Full-size", "Half-size", "Minimum-size"};

        unsigned item_current_idx_resolution = 0;
        for (unsigned i=0;i<screenSizes.size();i++) {
            if (screenSizes[i] == frame->d_resolution.getValue())
                item_current_idx_resolution = i;
        }

        ImGui::PushItemWidth(ImGui::CalcTextSize("Minimum-size").x * 1.5);
        if (visual::comboSelection(screenSizes,item_current_idx_resolution,std::string("Render size"))) {
            if (screenSizes[item_current_idx_resolution] != frame->d_resolution.getValue()) {
                frame->d_resolution.setValue(screenSizes[item_current_idx_resolution]);

                if(frame->d_resolution.getValue() == std::string("Full-size"))
                    getGLViewer()->set_rendering_factor(1.0);
                else if (frame->d_resolution.getValue() == std::string("Half-size"))
                    getGLViewer()->set_rendering_factor(0.5);
                else
                    getGLViewer()->set_rendering_factor(0.25);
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

        auto show_axis = frame->d_show_axis.getValue();
        if (ImGui::Checkbox("Show axis", &show_axis)) {
            frame->d_show_axis.setValue(show_axis);
        }

        ImGui::SameLine();

        auto show_bbox = frame->d_show_bbox.getValue();
        if (ImGui::Checkbox("Show bbox", &show_bbox)) {
            frame->d_show_bbox.setValue(show_bbox);
        }

        auto context = GLContext::getGlContext();

        ImGui::Separator();

        auto gl_cull_face = frame->d_GL_CULL_FACE.getValue();
        if (ImGui::Checkbox("GL_CULL_FACE", &gl_cull_face)) {
            frame->d_GL_CULL_FACE.setValue(gl_cull_face);
        }

        auto gl_blend = frame->d_GL_BLEND.getValue();
        if (ImGui::Checkbox("GL_BLEND", &gl_blend)) {
            frame->d_GL_BLEND.setValue(gl_blend);
        }

        auto gl_depth_test = frame->d_GL_DEPTH_TEST.getValue();
        if (ImGui::Checkbox("GL_DEPTH_TEST", &gl_depth_test)) {
            frame->d_GL_DEPTH_TEST.setValue(gl_depth_test);
        }

        auto gl_line_smooth = frame->d_GL_LINE_SMOOTH.getValue();
        if (ImGui::Checkbox("GL_LINE_SMOOTH", &gl_line_smooth)) {
            frame->d_GL_LINE_SMOOTH.setValue(gl_line_smooth);
        }

        auto gl_multisample = frame->d_GL_MULTISAMPLE.getValue();
        if (ImGui::Checkbox("GL_MULTISAMPLE", &gl_multisample)) {
            frame->d_GL_MULTISAMPLE.setValue(gl_multisample);
        }



                // ImGui::Indent();

                auto lmodel_ambient = frame->d_lmodel_ambient.getValue();
                if (ImGui::ColorEdit4("Ambient", lmodel_ambient.data(), ImGuiColorEditFlags_NoInputs)) {
                    frame->d_lmodel_ambient.setValue(lmodel_ambient);
                }

                auto gl_light_model_two_side = frame->d_GL_LIGHT_MODEL_TWO_SIDE.getValue();
                if (ImGui::Checkbox("LIGHT_MODEL_TWO_SIDE", &gl_light_model_two_side)) {
                    frame->d_GL_LIGHT_MODEL_TWO_SIDE.setValue(gl_light_model_two_side);
                }

                auto gl_light_model_local_viewer = frame->d_GL_LIGHT_MODEL_LOCAL_VIEWER.getValue();
                if (ImGui::Checkbox("GL_LIGHT_MODEL_LOCAL_VIEWER", &gl_light_model_local_viewer)) {
                    frame->d_GL_LIGHT_MODEL_LOCAL_VIEWER.setValue(gl_light_model_local_viewer);
                }

                auto gl_normalize = frame->d_GL_NORMALIZE.getValue();
                if (ImGui::Checkbox("GL_NORMALIZE", &gl_normalize)) {
                    frame->d_GL_NORMALIZE.setValue(gl_normalize);
                }

                auto gl_color_material = frame->d_GL_COLOR_MATERIAL.getValue();
                if (ImGui::Checkbox("GL_COLOR_MATERIAL", &gl_color_material)) {
                    frame->d_GL_COLOR_MATERIAL.setValue(gl_color_material);
                }


                auto gl_wireframe = frame->d_WIREFRAME.getValue();
                if (ImGui::Checkbox("GL_WIREFRAME", &gl_wireframe)) {
                    frame->d_WIREFRAME.setValue(gl_wireframe);
                }


                //        if (ImGui::TreeNode("Rendering")) {


                if (ImGui::TreeNode("Light")) {

            //            ImGui::SameLine();
            //            ImGui::ColorEdit3("Spec", context->getSceneLights().m_specref, ImGuiColorEditFlags_NoInputs);
            //            ImGui::SliderFloat("Twoside", & context->getSceneLights().m_lmodel_twoside[0],0,1);
            //            ImGui::SliderFloat("Local", & context->getSceneLights().m_lmodel_local[0],0,1);


        //        ImGui::Text("Light:");
        //        ImGui::SameLine();
                    if (ImGui::Button("Add")) {
                        frame->d_scene_lights.beginEdit().add_light();
                        frame->d_scene_lights.endEdit();
                    }

                    for (unsigned i=0;i<8;i++) {
                        const SceneLights::LighParams & light = frame->d_scene_lights.getValue().getLights(i);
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
                            frame->d_scene_lights.beginEdit().getLights(i).use = false;;
                            frame->d_scene_lights.endEdit();
                        }


                        bool directional = frame->d_scene_lights.getValue().getLights(i).lightPosition[3] == 1.0;

                        if (!directional) {
                            ImGui::SameLine();
                            if (ImGui::Checkbox(ss.str().c_str(),&draw)) {
                                frame->d_scene_lights.beginEdit().getLights(i).draw = draw;
                                frame->d_scene_lights.endEdit();
                            }
                        }

                        auto & bbox = context->getBBox();

                        ImGui::Indent();

                        if (ImGui::Checkbox("Directional", &directional)) {
                            if (directional) {
                                frame->d_scene_lights.beginEdit().getLights(i).lightPosition[3] = 1.0;
                                frame->d_scene_lights.beginEdit().getLights(i).draw = false;
                                frame->d_scene_lights.endEdit();
                            } else {
                                frame->d_scene_lights.beginEdit().getLights(i).lightPosition[3] = 0.0;
                                frame->d_scene_lights.beginEdit().getLights(i).draw = false;
                                frame->d_scene_lights.endEdit();
                            }
                        }

                        if (directional) {
                            float x = frame->d_scene_lights.getValue().getLights(i).lightPosition[0];
                            float y = frame->d_scene_lights.getValue().getLights(i).lightPosition[1];
                            float z = frame->d_scene_lights.getValue().getLights(i).lightPosition[2];

                            if (ImGui::InputFloat("X", &x)) {
                                frame->d_scene_lights.beginEdit().getLights(i).lightPosition[0] = x;
                                frame->d_scene_lights.endEdit();
                            }
                            if (ImGui::InputFloat("Y", &y)) {
                                frame->d_scene_lights.beginEdit().getLights(i).lightPosition[1] = y;
                                frame->d_scene_lights.endEdit();
                            }
                            if (ImGui::InputFloat("Z", &z)) {
                                frame->d_scene_lights.beginEdit().getLights(i).lightPosition[2] = z;
                                frame->d_scene_lights.endEdit();
                            }

                        } else {
                            if (ImGui::SliderFloat("X", &pos[0], bbox.minBBox()[0] * 2, bbox.maxBBox()[0] * 2)) {
                                frame->d_scene_lights.beginEdit().getLights(i).lightPosition[0] = pos[0];
                                frame->d_scene_lights.endEdit();
                            }
                            if (ImGui::SliderFloat("Y", &pos[1], bbox.minBBox()[1] * 2, bbox.maxBBox()[1] * 2)) {
                                frame->d_scene_lights.beginEdit().getLights(i).lightPosition[1] = pos[1];
                                frame->d_scene_lights.endEdit();
                            }
                            if (ImGui::SliderFloat("Z", &pos[2], bbox.minBBox()[2] * 2, bbox.maxBBox()[2] * 2)) {
                                frame->d_scene_lights.beginEdit().getLights(i).lightPosition[2] = pos[2];
                                frame->d_scene_lights.endEdit();
                            }
                        }

                        if (ImGui::ColorEdit4("Ambient", ambientLight.data(), ImGuiColorEditFlags_NoInputs)) {
                            frame->d_scene_lights.beginEdit().getLights(i).ambientLight = ambientLight;
                            frame->d_scene_lights.endEdit();
                        }
                        if (ImGui::ColorEdit4("Diffuse", diffuseLight.data(), ImGuiColorEditFlags_NoInputs)) {
                            frame->d_scene_lights.beginEdit().getLights(i).diffuseLight = diffuseLight;
                            frame->d_scene_lights.endEdit();
                        }
                        if (ImGui::ColorEdit4("Specular", specular.data(), ImGuiColorEditFlags_NoInputs)) {
                            frame->d_scene_lights.beginEdit().getLights(i).specular = specular;
                            frame->d_scene_lights.endEdit();
                        }
                        if (ImGui::InputFloat("Atenuation", &attenuation)) {
                            frame->d_scene_lights.beginEdit().getLights(i).attenuation = attenuation;
                            frame->d_scene_lights.endEdit();
                        }

                        ImGui::Unindent();

                        ImGui::PopID();
                    }
                    ImGui::TreePop();
                }

                // ImGui::Unindent();
            // }




//            ImGui::TreePop();
//        }


    }

};

}
