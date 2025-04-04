#pragma once

#include <assist/core/helper/BackTrace.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/visual/Utils.h>
#include <assist/gl/visual/VisualModel.h>
#include <assist/gl/GLRenderingFrame.h>
#include <assist/gl/camera/AbsoluteCamera.h>

namespace assist::gl {

class GLInteractionMenu : public BaseMenuGL {
private:
    std::vector<std::string> m_screenSizes; //must be defined before becose it's used in list option creation

public:
    GLInteractionMenu()
    : m_selected_id_camera(0)
    , m_selected_id_interaction(0)
    {}

    void init() override {}

    const char * name() const override { return "Interaction"; }

    void selectCamera() {
        ImGui::PushItemWidth(ImGui::CalcTextSize("AbsoluteCamera").x * 1.5);

        std::vector<std::string> camera_name;// = CameraFactory::getCameraKeys();
        std::vector<BaseCamera*> camera_ptr;

        camera_name.push_back("NO CAMERA");

        for (auto it=CameraFactory::getCameraKeys().cbegin();it!=CameraFactory::getCameraKeys().cend();it++) {
            camera_name.push_back(std::string("Create ") + (*it));
        }

        auto camera = getGLRenderingFrame()->getCamera();

        unsigned id=CameraFactory::getCameraKeys().size()+1;
        for (auto it = GLContext::getGlContext()->getAvailCamera().cbegin();it!=GLContext::getGlContext()->getAvailCamera().cend(); it++) {
            camera_name.push_back((*it)->getName());
            camera_ptr.push_back((*it));
            if (camera == (*it)) m_selected_id_camera = id;
            id++;
        }

        if (m_selected_id_camera>=camera_name.size()) m_selected_id_camera = 0;
        bool hasSelected_camera = visual::comboSelection(camera_name,m_selected_id_camera,std::string("Avalaible Camera"));
        if(hasSelected_camera) {
            if (m_selected_id_camera==0) {
                getGLRenderingFrame()->setCamera(NULL,NULL);
//                m_local_camera = NULL;
//                m_camera = NULL;
            } else if (m_selected_id_camera<=CameraFactory::getCameraKeys().size()) {
                auto local_camera = CameraFactory::createCamera(m_selected_id_camera-1);
                getGLRenderingFrame()->setCamera(local_camera,local_camera.get());
//                m_local_camera = CameraFactory::createCamera(m_selected_id_camera-1);
//                m_camera = m_local_camera.get();
            } else {
                auto camera = camera_ptr[m_selected_id_camera-CameraFactory::getCameraKeys().size()-1];
                getGLRenderingFrame()->setCamera(NULL,camera);
//                m_local_camera = NULL;
//                m_camera = camera_ptr[m_selected_id_camera-CameraFactory::getCameraKeys().size()-1];
            }
        }
        ImGui::PopItemWidth();
    }

    void selectInteraction() {
        ImGui::PushItemWidth(ImGui::CalcTextSize("Interaction").x * 1.5);

        std::vector<std::string> interaction_name;// = CameraFactory::getCameraKeys();
        std::vector<BaseInteraction*> interaction_ptr;

        interaction_name.push_back("NO INTERACTION");

        for (auto it=InteractionFactory::getRegisteredKeys().cbegin();it!=InteractionFactory::getRegisteredKeys().cend();it++) {
            interaction_name.push_back(std::string("Create ") + (*it));
        }

        auto interaction = getGLRenderingFrame()->getInteraction();

        unsigned id=InteractionFactory::getRegisteredKeys().size()+1;
        for (auto it = GLContext::getGlContext()->getAvailInteraction().cbegin();it!=GLContext::getGlContext()->getAvailInteraction().cend(); it++) {
            interaction_name.push_back((*it)->getName());
            interaction_ptr.push_back((*it));
            if (interaction == (*it)) m_selected_id_interaction = id;
            id++;
        }

        if (m_selected_id_interaction>=interaction_name.size()) m_selected_id_interaction = 0;
        bool hasSelected_interaction = visual::comboSelection(interaction_name,m_selected_id_interaction,std::string("Avalaible Interaction"));
        if(hasSelected_interaction) {
            if (m_selected_id_interaction==0) {
                getGLRenderingFrame()->setInteraction(NULL,NULL);
//                m_local_interaction = NULL;
//                m_interaction = NULL;
            } else if (m_selected_id_interaction<=InteractionFactory::getRegisteredKeys().size()) {
                auto interaction = InteractionFactory::createInteraction(m_selected_id_interaction-1);
                getGLRenderingFrame()->setInteraction(interaction,interaction.get());
//                m_local_interaction = InteractionFactory::createInteraction(m_selected_id_interaction-1);
//                m_interaction = m_local_interaction.get();
            } else {
                auto interaction = interaction_ptr[m_selected_id_interaction-InteractionFactory::getRegisteredKeys().size()-1];
                getGLRenderingFrame()->setInteraction(NULL,interaction);
//                m_local_interaction = NULL;
//                m_interaction = interaction_ptr[m_selected_id_interaction-InteractionFactory::getRegisteredKeys().size()-1];
            }
        }
        ImGui::PopItemWidth();

    }

    void showCamera() {
        auto m_camera = getGLRenderingFrame()->getCamera();
        if (m_camera == NULL) return;
        BaseCamera * camera = m_camera;

        ImGui::BeginChild("Camera",ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle);

        if (ImGui::TreeNodeEx("Camera",ImGuiTreeNodeFlags_DefaultOpen)) {

    //        Vector3 pos = camera->getPosition();
    //        Quat ori = camera->getOrientation();

    //        ImGui::SameLine();
    //        ImGui::Text("Camera Position:");

    //        ImGui::Text("%f %f %f", pos[0],
    //                                pos[1],
    //                                pos[2]);
    //        ImGui::Text("%f %f %f %f",ori[0],
    //                                  ori[1],
    //                                  ori[2],
    //                                  ori[3]);

//            ImGui::Separator();
            if(ImGui::Button("ResetView")) camera->resetCamera();

            auto params = camera->getCameraParams();
            for (unsigned i=0;i<params->size();i++) {
                auto p = params->get(i);
                ImGui::PushID(p.get());
                ImGui::BeginChild("##WindodgetChild",ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border);

                ImGui::Text("%s",p->getName().c_str());


                ImGui::SameLine();
                if (ImGui::Button("[]")) {
                    auto widget = visual::WidgetFactory::getFactory()->create(p);
                    if (widget) {
                        auto backend = core::Context::getRootContext()->internalData().get_or_create<visual::Backend>();
                        backend->getActiveWindow()->addPopupWidget(widget,camera->getName() + ":" + p->getName());
                    }
                }


                visual::BaseWidget::SPtr widget = p->internalData().get<visual::BaseWidget>();
                if (widget) {
                    ImGui::Separator();
                    widget->draw_widget(ImGui::GetWindowSize().x-20,ImGui::GetWindowSize().x-20);
                } else {
                    widget = visual::WidgetFactory::getFactory()->create(p);
                    if (widget) {
                        p->internalData().set<visual::BaseWidget>(widget);
                        ImGui::Separator();
                        widget->draw_widget(ImGui::GetWindowSize().x-20,ImGui::GetWindowSize().x-20);
                    }
                }

                ImGui::EndChild();
                ImGui::PopID();
            }
            ImGui::TreePop();
        }

        ImGui::EndChild();
    }

    void showInteraction() {
        auto m_interaction = getGLRenderingFrame()->getInteraction();
        if (m_interaction == NULL) return;

        BaseInteraction * interaction = m_interaction;

        ImGui::BeginChild("Interaction",ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle);


        if (ImGui::TreeNodeEx("Interaction",ImGuiTreeNodeFlags_DefaultOpen)) {
            for (auto it=interaction->getInteractionParams().cbegin();it!=interaction->getInteractionParams().cend();it++) {
                ImGui::PushID((*it).get());
                ImGui::BeginChild("##WindodgetChild",ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border);

                ImGui::Text("%s",(*it)->getName().c_str());

                ImGui::SameLine();
                if (ImGui::Button("[]")) {
                    auto widget = visual::WidgetFactory::getFactory()->create(*it);
                    if (widget) {
                        auto backend = core::Context::getRootContext()->internalData().get_or_create<visual::Backend>();
                        backend->getActiveWindow()->addPopupWidget(widget,interaction->getName() + ":" + (*it)->getName());
                    }
                }

                visual::BaseWidget::SPtr widget = (*it)->internalData().get<visual::BaseWidget>();
                if (widget) {
                    ImGui::Separator();
                    widget->draw_widget(ImGui::GetWindowSize().x-20,ImGui::GetWindowSize().x-20);
                } else {
                    widget = visual::WidgetFactory::getFactory()->create(*it);
                    if (widget) {
                        (*it)->internalData().set<visual::BaseWidget>(widget);
                        ImGui::Separator();
                        widget->draw_widget(ImGui::GetWindowSize().x-20,ImGui::GetWindowSize().x-20);
                    }
                }

                ImGui::EndChild();
                ImGui::PopID();
            }
            ImGui::TreePop();

        }

        ImGui::EndChild();
    }

    void pre_draw_gl() override {

    }

    void draw_menu() override {
        selectCamera();
        selectInteraction();
        showCamera();
        showInteraction();
    }







private:
    unsigned m_selected_id_camera;
    unsigned m_selected_id_interaction;

};

}
