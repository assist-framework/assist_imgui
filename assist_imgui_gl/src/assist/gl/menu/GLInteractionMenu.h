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
    : m_camera(NULL)
    , m_interaction(NULL)
    , m_selected_id_camera(0)
    , m_selected_id_interaction(0)
    {
        m_local_camera = CameraFactory::create("AbsoluteCamera");
        m_camera = m_local_camera.get();
        m_camera->resetCamera();
    }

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

        unsigned id=CameraFactory::getCameraKeys().size()+1;
        for (auto it = GLContext::getGlContext()->getAvailCamera().cbegin();it!=GLContext::getGlContext()->getAvailCamera().cend(); it++) {
            camera_name.push_back((*it)->getName());
            camera_ptr.push_back((*it));
            if (m_camera == (*it)) m_selected_id_camera = id;
            id++;
        }

        if (m_selected_id_camera>=camera_name.size()) m_selected_id_camera = 0;
        bool hasSelected_camera = visual::comboSelection(camera_name,m_selected_id_camera,std::string("Avalaible Camera"));
        if(hasSelected_camera) {
            if (m_selected_id_camera==0) {
                m_local_camera = NULL;
                m_camera = NULL;
            } else if (m_selected_id_camera<=CameraFactory::getCameraKeys().size()) {
                m_local_camera = CameraFactory::createCamera(m_selected_id_camera-1);
                m_camera = m_local_camera.get();
            } else {
                m_local_camera = NULL;
                m_camera = camera_ptr[m_selected_id_camera-CameraFactory::getCameraKeys().size()-1];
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

        unsigned id=InteractionFactory::getRegisteredKeys().size()+1;
        for (auto it = GLContext::getGlContext()->getAvailInteraction().cbegin();it!=GLContext::getGlContext()->getAvailInteraction().cend(); it++) {
            interaction_name.push_back((*it)->getName());
            interaction_ptr.push_back((*it));
            if (m_interaction == (*it)) m_selected_id_interaction = id;
            id++;
        }

        if (m_selected_id_interaction>=interaction_name.size()) m_selected_id_interaction = 0;
        bool hasSelected_interaction = visual::comboSelection(interaction_name,m_selected_id_interaction,std::string("Avalaible Interaction"));
        if(hasSelected_interaction) {
            if (m_selected_id_interaction==0) {
                m_local_interaction = NULL;
                m_interaction = NULL;
            } else if (m_selected_id_interaction<=InteractionFactory::getRegisteredKeys().size()) {
                m_local_interaction = InteractionFactory::createInteraction(m_selected_id_interaction-1);
                m_interaction = m_local_interaction.get();
            } else {
                m_local_interaction = NULL;
                m_interaction = interaction_ptr[m_selected_id_interaction-InteractionFactory::getRegisteredKeys().size()-1];
            }
        }
        ImGui::PopItemWidth();

    }


    void pre_draw_gl() override {
        if (m_camera) {
//            glMatrixMode(GL_PROJECTION);  // Select The Projection Matrix
//            glLoadIdentity();                // Reset The Projection Matrix
//            glMatrixMode(GL_MODELVIEW);  // Select The Model View Matrix
//            glLoadIdentity();               // Reset The Model View Matrix

            m_camera->renderCamera(getGLRenderingFrame()->getViewPort().x,
                                   getGLRenderingFrame()->getViewPort().y);
        }
    }

    void draw_menu() override {
        selectCamera();
        selectInteraction();

        showCamera();
        showInteraction();
    }

    void showCamera() {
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
        if (m_interaction == 0) return;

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

    void loadFromXml(core::helper::TreeElement::SPtr menu) {
        for (unsigned i=0;i<menu->childs().size();i++) {
            auto xml = menu->childs()[i];

            if (xml->Value() == "Camera") {
                bool dynamic;
                xml->getAttribute("dynamic",dynamic);

                if (dynamic) {
                    std::string className;
                    xml->getAttribute("className",className);
                    m_local_camera = CameraFactory::create(className);
                    m_camera = m_local_camera.get();
                } else {
                    size_t id;
                    xml->getAttribute("id",id);

                    for (auto it = GLContext::getGlContext()->getAvailCamera().cbegin();it!=GLContext::getGlContext()->getAvailCamera().cend(); it++) {
                        if ((*it)->getCameraId() == id) {
                            m_camera = (*it);
                        }
                    }
                }

                if (m_camera == NULL) {
                    std::cerr << "Cannot load or create camera" << std::endl;
                    return;
                }

                auto params=m_camera->getCameraParams();
                for (unsigned i=0;i<params->size();i++) {
                    auto param = params->get(i);
                    if (! xml->Attribute(param->getName())) continue;

                    std::string p;
                    xml->getAttribute(param->getName(),p);
                    param->setValueString(p.c_str());
                }
            } else if (xml->Value() == "Interaction") {
                bool dynamic;
                xml->getAttribute("dynamic",dynamic);

                if (dynamic) {
                    std::string className;
                    xml->getAttribute("className",className);
                    m_local_interaction = InteractionFactory::create(className);
                    m_interaction = m_local_interaction.get();
                } else {
                    size_t id;
                    xml->getAttribute("id",id);

                    for (auto it = GLContext::getGlContext()->getAvailInteraction().cbegin();it!=GLContext::getGlContext()->getAvailInteraction().cend(); it++) {
                        if ((*it)->getInteractionId() == id) {
                            m_interaction = (*it);
                        }
                    }
                }

                if (m_interaction == NULL) {
                    std::cerr << "Cannot load or create interaction" << std::endl;
                    return;
                }

                for (auto it=m_interaction->getInteractionParams().cbegin();it!=m_interaction->getInteractionParams().cend();it++) {
                    if (! xml->Attribute((*it)->getName())) continue;

                    std::string p;
                    xml->getAttribute((*it)->getName(),p);
                    (*it)->setValueString(p.c_str());
                }
            }
        }

//        }
    }

    void saveToXml(core::helper::TreeElement::SPtr e) {
        auto menu = core::helper::TreeElement::create(className());
        if (m_camera) {
            auto c = core::helper::TreeElement::create("Camera");
            c->setAttribute("className",m_camera->getClassName());
            c->setAttribute("id",m_camera->getCameraId());
            c->setAttribute("dynamic",m_local_camera!=NULL);

            auto params=m_camera->getCameraParams();
            for (unsigned i=0;i<params->size();i++) {
                auto param = params->get(i);
                param->save(c);
            }

            menu->insertEndChild(c);
        }
        if (m_interaction) {
            auto c = core::helper::TreeElement::create("Interaction");
            c->setAttribute("className", m_interaction->getClassName());
            c->setAttribute("id",m_interaction->getInteractionId());
            c->setAttribute("dynamic",m_local_interaction!=NULL);

            for (auto it=m_interaction->getInteractionParams().cbegin();it!=m_interaction->getInteractionParams().cend();it++) {
                (*it)->save(c);
            }

            menu->insertEndChild(c);
        }

        if (menu->attributes().size() || menu->childs().size())
            e->insertEndChild(menu);
    }

    void handleMouseEvents(const ImVec2 & mouse_pos) {
        //Capture mouse event for GL camera settings
        // ImGui::SetItemUsingMouseWheel();
        ImGui::SetItemKeyOwner(ImGuiKey_MouseWheelY);

        if(ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            mouseLeftPressed(mouse_pos.x,mouse_pos.y);
        } else if(ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
            mouseRightPressed(mouse_pos.x,mouse_pos.y);
        } else if (ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
            mouseMoveEvent(mouse_pos.x,mouse_pos.y);
        } else if (ImGui::IsMouseDragging(ImGuiMouseButton_Right)) {
            mouseMoveEvent(mouse_pos.x,mouse_pos.y);
        } else if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            mouseLeftReleased();
        } else if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            mouseRightReleased();
        }

        float MW = ImGui::GetIO().MouseWheel;
        if(MW != 0.0) wheelEvent(ImGui::GetIO().MouseWheel);
    }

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

    void post_draw_gl() override {
        auto mouse_pos = ImGui::GetMousePos();

        if (mouse_pos.x<getGLRenderingFrame()->getViewPortTopLeft().x) return;
        if (mouse_pos.y<getGLRenderingFrame()->getViewPortTopLeft().y) return;

        handleMouseEvents(mouse_pos-getGLRenderingFrame()->getViewPortTopLeft());
    }
private:
    std::shared_ptr<BaseCamera> m_local_camera; //in cast the camera was created by the factory --> keep the pointer
    std::shared_ptr<BaseInteraction> m_local_interaction; //in cast the camera was created by the factory

    BaseCamera * m_camera;
    BaseInteraction * m_interaction;

    unsigned m_selected_id_camera;
    unsigned m_selected_id_interaction;

};

}
