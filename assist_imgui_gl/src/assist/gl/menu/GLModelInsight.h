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
    , m_bottom_height(0) {
        memset(m_filter,0,256);
    }

    const char * name() const override { return "Selection"; }



    static void DrawEye(ImDrawList* dl, const ImVec2& min, const ImVec2& max, bool visible, ImU32 color)
    {
        const ImVec2 c = (min + max) * 0.5f;
        const float w = (max.x - min.x) * 0.42f;
        const float h = (max.y - min.y) * 0.28f;
        const float pupil = w * 0.35f;

        // Eye outline
        dl->PathClear();
        const int seg = 26;
        for (int i = 0; i <= seg; i++)
        {
            float t = (float)i / seg * IM_PI * 2.0f;
            float x = c.x + cosf(t) * w;
            float y = c.y + sinf(t) * h;
            dl->PathLineTo(ImVec2(x, y));
        }
        dl->PathStroke(color, true, 2.0f);

        // Pupil (only when visible)
        if (visible)
            dl->AddCircleFilled(c, pupil, color);

        // Slash (when hidden)
        if (!visible)
            dl->AddLine(min, max, color, 2.0f);
    }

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
        bool visible = (bool) model->d_show.getValue();

        ImVec2 p = ImGui::GetCursorScreenPos();
        ImVec2 size(15, 15);

        if (ImGui::InvisibleButton("##eye", size))
            model->d_show.setValue(! model->d_show.getValue());

        ImDrawList* dl = ImGui::GetWindowDrawList();
        DrawEye(dl, p, p+size, visible, IM_COL32(255,255,255,255));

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
            for(auto it = core::Context::getRootContext()->getNodes().cbegin(); it!=core::Context::getRootContext()->getNodes().cend(); ++it) {
                BaseVisualModel::SPtr model = get_gl(*it);
                if (model == NULL) continue;

//                auto & bbox = model->getBBox();
//                if (bbox[0] >= bbox[3]) continue;
//                if (bbox[1] >= bbox[4]) continue;
//                if (bbox[2] >= bbox[5]) continue;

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
                visual::TreeViewFactory::invoke(model.get());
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
    char m_filter[256];

    BaseVisualModel::WPtr m_selected_models;

};

}
