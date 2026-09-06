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
    : m_height(0)
    , m_bottom_height(300)
    , m_selected_models(NULL) {
        memset(m_filter,0,256);
    }

    const char * name() const override { return "Selection"; }



    static void DrawEye(ImDrawList* dl, const ImVec2& min, const ImVec2& max, bool visible, ImU32 color)
    {
        // Si l'œil n'est pas visible → couleur grise
        if (!visible)
            color = IM_COL32(128,128,128,255);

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
        dl->PathStroke(color, ImDrawFlags_Closed, 2.0f);

        // Pupil (only when visible)
        if (visible)
            dl->AddCircleFilled(c, pupil, color);

        // Slash (when hidden)
        if (!visible)
            dl->AddLine(min, max, color, 2.0f);
    }

    void draw_menu() override {
        if (m_height==0) {
            m_height = ImGui::GetContentRegionAvail().y - m_bottom_height - 5;
        }

        m_selected_models = GLContext::getGlContext()->selectedModel();

        if (m_selected_models == NULL) {
            ImGui::BeginChild("GLModelInsight", ImGui::GetContentRegionAvail(),true);
                showNavigation();
            ImGui::EndChild();
        } else {
            visual::Splitter("##Selection_Splitter", false, 4.0f, &m_height, &m_bottom_height, 200.0f, 100.0f);
            m_bottom_height=ImGui::GetContentRegionAvail().y - m_height - 5;
            ImGui::BeginChild("GLModelInsight", ImVec2(ImGui::GetContentRegionAvail().x-5, m_height),true);
                showNavigation();
            ImGui::EndChild();

            ImGui::BeginChild("WidgetInsight", ImVec2(ImGui::GetContentRegionAvail().x-5, m_bottom_height),true);
                showSelection();
            ImGui::EndChild();
        }
    }

    // Keep ancestors of matching renderers, but prune entirely empty branches.
    static bool isDisplayable(BaseVisualModel * model, const std::string & filter)
    {
        if (!model->isEmpty() &&
            (filter.empty() || visual::to_lower(model->getClassName()).find(filter) != std::string::npos))
            return true;

        for (auto * child : model->getChilds()) {
            if (isDisplayable(child, filter)) return true;
        }
        return false;
    }

    static bool hasDisplayableChild(BaseVisualModel * model, const std::string & filter)
    {
        for (auto * child : model->getChilds()) {
            if (isDisplayable(child, filter)) return true;
        }
        return false;
    }

    void showObject(BaseVisualModel * model, const std::string & filter)
    {
        if (!isDisplayable(model, filter)) return;

        ImGui::PushID(model);

        // NECESSAIRE POUR CHAQUE ITEM (sinon recursion casse la table)
        ImGui::TableNextRow();

        // ===== COL 0 = TREE =====
        ImGui::TableNextColumn();

        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow
                                 | ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_DefaultOpen;

        if (model->isSelected()) flags |= ImGuiTreeNodeFlags_Selected;
        if (!hasDisplayableChild(model, filter)) flags |= ImGuiTreeNodeFlags_Leaf;

        // bool opened = ImGui::TreeNodeEx(model->getClassName().c_str(), flags);
        bool opened = ImGui::TreeNodeEx("##node", flags);
        ImGui::SameLine();
        ImGui::TextUnformatted(model->getName());
        if (ImGui::IsItemClicked()) {
            if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                visual::MainWindow * mw = visual::MainWindow::getActiveWindow();
                if (mw) {
                    mw->addPopupWidget([model]() {
                        visual::TabViewFactory::invoke(model);
                        return true;
                    },model->getName());
                }
            }

            GLContext::getGlContext()->select(model, ImGui::GetIO().KeyShift);
            m_selected_models = GLContext::getGlContext()->selectedModel();
        }

        ImGui::SameLine();
        ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 0.55f),"%s",model->getClassName().c_str());

        if (ImGui::IsItemClicked()) {
            if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                visual::MainWindow * mw = visual::MainWindow::getActiveWindow();
                if (mw) {
                    mw->addPopupWidget([model]() {
                        visual::TabViewFactory::invoke(model);
                        return true;
                    },model->getName());
                }
            }
            GLContext::getGlContext()->select(model, ImGui::GetIO().KeyShift);
            m_selected_models = GLContext::getGlContext()->selectedModel();
        }

        // ===== COL 1 = EYE =====
        ImGui::TableNextColumn();
        {
            bool visible = model->d_show.getValue();

            ImVec2 p = ImGui::GetCursorScreenPos();
            ImVec2 size(15, 15);

            if (ImGui::InvisibleButton("##eye", size))
                model->d_show.setValue(!model->d_show.getValue());

            ImDrawList* dl = ImGui::GetWindowDrawList();
            DrawEye(dl, p, p+size, visible, IM_COL32(255,255,255,255));
        }

        if (opened) {
            for (auto c : model->getChilds()) {
                if (hasDisplayableChild(c, filter)) continue;
                showObject(c, filter);
            }

            for (auto c : model->getChilds()) {
                if (!hasDisplayableChild(c, filter)) continue;
                showObject(c, filter);
            }
            ImGui::TreePop();
        }

        ImGui::PopID();
    }

    void showNavigation() {
//        double paneWidth = ImGui::GetWindowSize().x;

        ImGui::TextDisabled("Shift+click: multi-select | Alt+click: pick in view");
        ImGui::InputText("Filter", m_filter, 256);
        auto filter = visual::to_lower(m_filter);

//        ImGui::GetWindowDrawList()->AddRectFilled(
//                ImGui::GetCursorScreenPos(),
//                ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
//                ImColor(100,000,100), ImGui::GetTextLineHeight() * 0.25f);

//        ImGui::Spacing(); ImGui::SameLine();
//        bool fit_to_new_selection = false;

        if (ImGui::BeginTable("tree", 2, ImGuiTableFlags_None)) {
            ImGui::TableSetupColumn(NULL, ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn(NULL, ImGuiTableColumnFlags_WidthFixed, 20.0f);

            // ImGui::TableHeadersRow();

            // showObject(gl::GLContext::getGlContext(),filter);
            for (auto c : gl::GLContext::getGlContext()->getChilds())
                showObject(c, filter);

            ImGui::EndTable();
        }

//        if (ImGui::TreeNodeEx("GL Models",ImGuiTreeNodeFlags_DefaultOpen)) {
//            for(auto it = gl::GLContext::getGlContext()->getChilds().cbegin(); it!=gl::GLContext::getGlContext()->getChilds().cend(); ++it) {
////                BaseVisualModel::SPtr model = (*it)->internalData().get<BaseVisualModel>();
////                if (model == NULL) continue;

////                auto & bbox = model->getBBox();
////                if (bbox[0] >= bbox[3]) continue;
////                if (bbox[1] >= bbox[4]) continue;
////                if (bbox[2] >= bbox[5]) continue;

//                showObject(*it,filter);

//            }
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
        if (m_selected_models) {
            double paneWidth = ImGui::GetWindowSize().x;

            ImGui::GetWindowDrawList()->AddRectFilled(
                    ImGui::GetCursorScreenPos(),
                    ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
                    ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);

            ImGui::Spacing(); ImGui::SameLine();
        // ImGui::TextUnformatted(m_selected_models->getName());

            ImGui::PushID(m_selected_models);
                visual::TreeViewFactory::invoke(m_selected_models);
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



//    void post_draw_gl() override {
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
//    }

//    void selectModel(BaseVisualModel * v) {
//        m_selected_models = v;
//    }

private:
    float m_height,m_bottom_height;
    char m_filter[256];

    BaseVisualModel * m_selected_models;

};

}
