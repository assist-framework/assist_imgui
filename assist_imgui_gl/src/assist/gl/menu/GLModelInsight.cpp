#include <assist/gl/menu/GLModelInsight.h>
#include <assist/gl/GLMenu.h>

namespace assist::gl {

int GLModelInsightInt = GLMenu::addMenu<GLModelInsight>(1);


template<class NODE, class DATA>
static inline void drawParam(NODE * /*node*/, std::shared_ptr<DATA> params) {
    ImGuiID id = (size_t) params.get();
//    ImGui::PushID(params.get());
    ImGui::BeginChild(id,ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle);
//    if (ImGui::TreeNodeEx("",ImGuiTreeNodeFlags_DefaultOpen)) {
    if (ImGui::TreeNodeEx("",0)) {
        ImGui::SameLine();
        ImGui::Text("%s",params->getName());

        auto wid = visual::get_widget(params.get());
        if (wid) visual::WidgetFactory::draw(wid);

        ImGui::TreePop();
    } else {
        ImGui::SameLine();
        ImGui::Text("%s",params->getName());
    }

    ImGui::EndChild();
}

static void draw_task(core::TaskNode::SPtr task) {
    for (auto it=task->getParams().cbegin();it!=task->getParams().cend();it++) {
        drawParam(task.get(), *it);
    }
}

static void draw_data(core::BaseDataNode::SPtr data) {
    ImGui::PushID(data.get());
    ImGui::BeginChild("##DataChild",ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border);
    ImGui::Text("Value");

    auto wid = visual::get_widget(data.get());
    if (wid) visual::WidgetFactory::draw(wid);

    ImGui::EndChild();
    ImGui::PopID();

    for (auto it=data->getParams().cbegin();it!=data->getParams().cend();it++) {
        drawParam(data.get(), *it);
    }
}


int draw_tree_fact = visual::TreeViewFactory::add<gl::BaseVisualModel>([](gl::BaseVisualModel * node) {
    if (ImGui::TreeNodeEx(node->getFullName().c_str(),ImGuiTreeNodeFlags_DefaultOpen)) {
//        if (ImGui::TreeNode(node->getFullName().c_str())) {

        ImGuiID id = (size_t) node;
        ImGui::BeginChild(id,ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle);
        ImGui::Text("VisualParams");
        ImGui::Separator();
        for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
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

            ImGui::EndChild();
        }

//            visual::drawSelectedNode(node->getNode(),m_widget_node,m_widget_draw);

        ImGui::TreePop();
    }
});

}
