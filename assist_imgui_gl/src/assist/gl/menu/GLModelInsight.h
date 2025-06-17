#pragma once

#include <assist/core/helper/BackTrace.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/visual/Utils.h>
#include <assist/gl/visual/VisualModel.h>
#include <assist/gl/GLRenderingFrame.h>
#include <assist/visual/VisualFactory.h>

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

//        bool selected = isSelected(model);
        if (ImGui::Selectable(model->getFullName().c_str())) {
            selectModel(model);
        }
        ImGui::PopID();
    }

    void showNavigation() {
//        double paneWidth = ImGui::GetWindowSize().x;

        ImGui::InputText("Filter", m_filter, 256);
        auto filter = visual::to_lower(m_filter);

//        ImGui::GetWindowDrawList()->AddRectFilled(
//                ImGui::GetCursorScreenPos(),
//                ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
//                ImColor(100,000,100), ImGui::GetTextLineHeight() * 0.25f);

//        ImGui::Spacing(); ImGui::SameLine();
//        bool fit_to_new_selection = false;

//        if (ImGui::TreeNodeEx("GL Models",ImGuiTreeNodeFlags_DefaultOpen)) {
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
//            ImGui::TreePop();
//        }


//        if (ImGui::TreeNodeEx("Empty Models")) {
//            auto models = GLContext::getVisualModelFromContext();
//            for (auto it = models.cbegin(); it != models.cend(); ++it) {
//                auto model = (*it).lock();
//                if (model == NULL) continue;

//                auto & bbox = model->getBBox();
//                if (bbox[0] < bbox[3]) continue;
//                if (bbox[1] < bbox[4]) continue;
//                if (bbox[2] < bbox[5]) continue;

//                showObject(model,filter);
//            }
//            ImGui::TreePop();
//        }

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

        auto model = m_selected_models.lock();
        if (model) {
            ImGui::PushID(model.get());
                visual::TreeViewFactory::draw(model.get());
            ImGui::PopID();
        }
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

    void selectModel(BaseVisualModel::WPtr v) {
        m_selected_models = v;
    }

private:
    float m_height,m_bottom_height;
    visual::BaseWidget::SPtr m_widget;
    char m_filter[256];

    BaseVisualModel::WPtr m_selected_models;

};

}
