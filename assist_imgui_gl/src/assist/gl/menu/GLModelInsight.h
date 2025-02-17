#pragma once

#include <assist/core/helper/BackTrace.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/visual/Utils.h>
#include <assist/gl/visual/VisualModel.h>
#include <assist/gl/GLRenderingFrame.h>
#include <assist/visual/ActionMenuNodeFactory.h>

namespace assist::gl {

class GLModelInsight : public BaseMenuGL {
public:

    GLModelInsight()
    : m_height(400)
    , m_bottom_height(0)
    , m_widget(NULL)
    {
        memset(m_filter,0,256);
    }

    const char * name() const override { return "Selection"; }

    void draw_menu() override {
//        if (m_widget) {
            visual::Splitter("##Selection_Splitter", false, 4.0f, &m_height, &m_bottom_height, 200.0f, 100.0f);
            m_bottom_height=ImGui::GetContentRegionAvail().y - m_height;
            ImGui::BeginChild("GLModelInsight", ImVec2(ImGui::GetContentRegionAvail().x-5, m_height),true);
                showNavigation();
            ImGui::EndChild();

            ImGui::BeginChild("WidgetInsight", ImVec2(ImGui::GetContentRegionAvail().x-5, m_bottom_height),true);
//                showWidget();
                showSelection();
            ImGui::EndChild();
//        } else {
//            ImGui::BeginChild("GLModelInsight", ImVec2(ImGui::GetContentRegionAvail().x-5, ImGui::GetContentRegionAvail().y),true);
//                showSelection(frame);
//            ImGui::EndChild();
//        }
    }

    void showObject(BaseVisualModel::SPtr model, const std::string & filter) {
        if (!filter.empty()) {
            auto match = visual::to_lower(model->getFullName()).find(filter);
            if (match == std::string::npos) return;
        }

        ImGui::PushID(model.get());
        std::stringstream ss;
        ss << "##" << model.get();
        bool b = (bool) model->d_show.getValue();
        if (ImGui::Checkbox(ss.str().c_str(), &b)) {
            model->d_show.setValue(! model->d_show.getValue());
        }

        ImGui::SameLine();

        bool selected = isSelected(model);
        if (ImGui::Selectable(model->getFullName().c_str(), selected)) {
//                    fit_to_new_selection = true;

            if(ImGui::IsKeyDown(ImGuiKey_LeftCtrl)||ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
                selectModel(model);
            } else {
                clearSelect();
                selectModel(model);
            }
        }
        ImGui::PopID();
    }

    void showNavigation() {
        double paneWidth = ImGui::GetWindowSize().x;

        ImGui::InputText("Filter", m_filter, 256);
        auto filter = visual::to_lower(m_filter);

        ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
                ImColor(100,000,100), ImGui::GetTextLineHeight() * 0.25f);

        ImGui::Spacing(); ImGui::SameLine();
//        bool fit_to_new_selection = false;

        if (ImGui::TreeNodeEx("GL Models",ImGuiTreeNodeFlags_DefaultOpen)) {
            auto models = GLContext::getVisualModelFromContext();
            for (auto it = models.cbegin(); it != models.cend(); ++it) {
                auto model = (*it).lock();
                if (model == NULL) continue;

                auto & bbox = model->getBBox();
                if (bbox[0] >= bbox[3]) continue;
                if (bbox[1] >= bbox[4]) continue;
                if (bbox[2] >= bbox[5]) continue;

                showObject(model,filter);
            }
            ImGui::TreePop();
        }


        if (ImGui::TreeNodeEx("Empty Models")) {
            auto models = GLContext::getVisualModelFromContext();
            for (auto it = models.cbegin(); it != models.cend(); ++it) {
                auto model = (*it).lock();
                if (model == NULL) continue;

                auto & bbox = model->getBBox();
                if (bbox[0] < bbox[3]) continue;
                if (bbox[1] < bbox[4]) continue;
                if (bbox[2] < bbox[5]) continue;

                showObject(model,filter);
            }
            ImGui::TreePop();
        }

//        if (fit_to_new_selection) {
//            if (frame->getCamera()) {
//                frame->getContext()->fit_view_to_selection();
//        }
    }

    void showSelection() {
        double paneWidth = ImGui::GetWindowSize().x;

        ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
                ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);

        ImGui::Spacing(); ImGui::SameLine();
        ImGui::TextUnformatted("Selection");

        for (auto it = getSelectedModels().cbegin(); it != getSelectedModels().cend(); ++it) {
            auto model = (*it).lock();
            if (model == NULL) continue;

            ImGui::PushID(model.get());
                drawVisualModel(model);
            ImGui::PopID();
        }
    }

    void drawVisualModel(gl::BaseVisualModel::SPtr node) {
        if (ImGui::TreeNodeEx(node->getFullName().c_str(),ImGuiTreeNodeFlags_DefaultOpen)) {
//        if (ImGui::TreeNode(node->getFullName().c_str())) {

            ImGuiID id = (size_t) node.get();
            ImGui::BeginChild(id,ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle);
            ImGui::Text("VisualParams");
            ImGui::Separator();
            for (auto it=node->getData().cbegin();it!=node->getData().cend();it++) {
                drawParam(node, *it);
            }
            ImGui::EndChild();

            auto assist = node->getNode().lock();
            if (assist) {
                ImGuiID id_assist = (size_t) assist.get();
                ImGui::BeginChild(id_assist,ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle);
                ImGui::Text("Assist Node");
                ImGui::Separator();

                if (core::TaskNode::SPtr task = std::dynamic_pointer_cast<core::TaskNode>(assist)) draw_task(task);
                else if (core::BaseDataNode::SPtr data = std::dynamic_pointer_cast<core::BaseDataNode>(assist)) draw_data(data);
                else if (core::GroupNode::SPtr data = std::dynamic_pointer_cast<core::GroupNode>(assist)) draw_group(data);

                ImGui::EndChild();
            }

//            visual::drawSelectedNode(node->getNode(),m_widget_node,m_widget_draw);

            ImGui::TreePop();
        }

//        ImGui::PopID();
    }

//    void showWidget() {
//        float x = ImGui::GetContentRegionAvail().x-40;
//        ImGui::Text("%s",m_widget->getPathName().c_str());

//        ImGui::SameLine();
//        ImGui::SetCursorPosX(x);
//        if (ImGui::Button("[]")) {
//            visual::MainWindow::getActiveWindow()->addPopupWidget(m_widget);
//            m_widget = NULL;
//            return;
//        }
//        ImGui::SameLine();
//        if (ImGui::Button("x")) {
//            m_widget = NULL;
//            return;
//        }

//        ImGui::Separator();
//        m_widget->draw_widget(ImGui::GetContentRegionAvail().x-5,ImGui::GetContentRegionAvail().y);
//    }


    template<class NODE, class DATA>
    inline void drawParam(std::shared_ptr<NODE> node, std::shared_ptr<DATA> params) {
        ImGuiID id = (size_t) params.get();
    //    ImGui::PushID(params.get());
        ImGui::BeginChild(id,ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle);
    //    if (ImGui::TreeNodeEx("",ImGuiTreeNodeFlags_DefaultOpen)) {
        if (ImGui::TreeNodeEx("",0)) {
            ImGui::SameLine();
            ImGui::Text("%s",params->getName().c_str());

            ImGui::SameLine();
            if (ImGui::Button("[]")) {
                auto widget = visual::WidgetFactory::getFactory()->create(params);
                if (widget) {
                    auto backend = core::Context::getRootContext()->internalData().get_or_create<visual::Backend>();
                    backend->getActiveWindow()->addPopupWidget(widget, node->getName() + ":" + params->getName());
                }
            }

            visual::BaseWidget::SPtr widget = params->internalData().template get<visual::BaseWidget>();
            if (widget) {
                ImGui::Separator();
                widget->draw_widget(ImGui::GetWindowSize().x-20,ImGui::GetWindowSize().x-20);
            } else {
                visual::BaseWidget::SPtr widget = visual::WidgetFactory::getFactory()->create(params);
                if (widget) {
                    params->internalData().template set<visual::BaseWidget>(widget);
                    ImGui::Separator();
                    widget->draw_widget(ImGui::GetWindowSize().x-20,ImGui::GetWindowSize().x-20);
                }
            };

            ImGui::TreePop();
        } else {
            ImGui::SameLine();
            ImGui::Text("%s",params->getName().c_str());
        }

        ImGui::EndChild();
    //    ImGui::PopID();
    }


    void draw_task(core::TaskNode::SPtr task) {
        for (auto it=task->getParams().cbegin();it!=task->getParams().cend();it++) {
            drawParam(task, *it);
        }
    }

    void draw_data(core::BaseDataNode::SPtr data) {
        ImGui::PushID(data.get());
        ImGui::BeginChild("##DataChild",ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border);
        ImGui::Text("Value");



        ImGui::SameLine();
        if (ImGui::Button("[]")) {
            auto widget = visual::WidgetFactory::getFactory()->create(data);
            if (widget) {
                auto backend = core::Context::getRootContext()->internalData().get_or_create<visual::Backend>();
                backend->getActiveWindow()->addPopupWidget(widget, data->getName() + ":value");
            }
        }

        visual::BaseWidget::SPtr widget = data->internalData().get<visual::BaseWidget>();
        if (widget==NULL) {
            widget = visual::WidgetFactory::getFactory()->create(data);
            if (widget) {
                data->internalData().set<visual::BaseWidget>(widget);
                widget->draw_widget(ImGui::GetWindowSize().x-20,ImGui::GetWindowSize().x-20);
            }
        } else {
            widget->draw_widget(ImGui::GetWindowSize().x-20,ImGui::GetWindowSize().x-20);
        }

        ImGui::EndChild();
        ImGui::PopID();

        for (auto it=data->getParams().cbegin();it!=data->getParams().cend();it++) {
            drawParam(data, *it);
        }
    }

    void draw_group(core::GroupNode::SPtr group) {
        for (auto it=group->getParams().cbegin();it!=group->getParams().cend();it++) {
            drawParam(group, *it);
        }
    }

    void post_draw_gl() {
//        m_context_gl.setScreenSize(m_currScreenSize.x,m_currScreenSize.y);
//        m_context_gl.clear();
//        m_context_gl.draw();

//        glDisable(GL_DEPTH);
//        for (auto it=m_selected_models.cbegin();it!=m_selected_models.cend();it++) {
//            auto model = (*it).lock();
//            if (model==NULL) continue;

//            model->preDraw(&flag);
//            model->draw(&flag);
//            model->drawTransparent(&flag);
//            model->postDraw(&flag);
//        }
    }


    bool isSelected(BaseVisualModel::WPtr v) {
        auto vm = v.lock().get();
        for (auto it = m_selected_models.cbegin();it!=m_selected_models.cend();it++) {
            if ((*it).lock().get() == vm) return true;
        }
        return false;
    }

    void selectModel(BaseVisualModel::WPtr v) {
        if (isSelected(v)) return;
        m_selected_models.push_back(v);
    }

    void unSelectModel(BaseVisualModel::WPtr v) {
        auto vm = v.lock().get();
        for (auto it = m_selected_models.cbegin();it!=m_selected_models.cend();it++) {
            if ((*it).lock().get() == vm) {
                m_selected_models.erase(it);
                return;
            }
        }
    }

    void clearSelect() {
        m_selected_models.clear();
    }

    std::vector<BaseVisualModel::WPtr> & getSelectedModels() { return m_selected_models; }


private:
    float m_height,m_bottom_height;
    visual::BaseWidget::SPtr m_widget;
    bool m_camera_selected;
    char m_filter[256];

    std::vector<BaseVisualModel::WPtr> m_selected_models;

};

}
