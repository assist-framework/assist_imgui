#include <assist/gl/menu/GLModelInsight.h>
#include <assist/gl/GLMenu.h>

namespace assist::gl {

int GLModelInsightInt = GLMenu::addMenu<GLModelInsight>(1);


template<class NODE, class DATA>
static inline void drawParam(NODE * /*node*/, DATA * params) {
    ImGuiID id = (size_t) params;
//    ImGui::PushID(params.get());
    ImGui::BeginChild(id,ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Borders|ImGuiChildFlags_FrameStyle);
//    if (ImGui::TreeNodeEx("",ImGuiTreeNodeFlags_DefaultOpen)) {
    if (ImGui::TreeNodeEx("",0)) {
        ImGui::SameLine();
        ImGui::Text("%s",params->getName());

        auto widget = visual::get_widget(params);
        if (widget) widget->draw();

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
    ImGui::BeginChild("##DataChild",ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Borders);
    ImGui::Text("Value");

    auto widget = visual::get_widget(data.get());
    if (widget) widget->draw();

    ImGui::EndChild();
    ImGui::PopID();

    for (auto it=data->getParams().cbegin();it!=data->getParams().cend();it++) {
        drawParam(data.get(), *it);
    }
}


int draw_tree_fact = visual::TreeViewFactory::add<gl::BaseVisualModel>([](gl::BaseVisualModel * node) {
    if (ImGui::TreeNodeEx(node->getClassName().c_str(),ImGuiTreeNodeFlags_DefaultOpen)) {
//        if (ImGui::TreeNode(node->getFullName().c_str())) {

        ImGuiID id = (size_t) node;
        ImGui::BeginChild(id,ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Borders|ImGuiChildFlags_FrameStyle);
        ImGui::Text("VisualParams");
        ImGui::Separator();
        for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
            drawParam(node, *it);
        }

        ImGui::Text("BBox : %f %f %f \n %f %f %f",node->getBBox().minBBoxPtr()[0],node->getBBox().minBBoxPtr()[1],node->getBBox().minBBoxPtr()[2]
                                                 ,node->getBBox().maxBBoxPtr()[0],node->getBBox().maxBBoxPtr()[1],node->getBBox().maxBBoxPtr()[2]);
        ImGui::EndChild();

        if (auto * owner = dynamic_cast<BaseVisualModelOwner*>(node)) {
            ImGui::Separator();
            visual::TreeViewFactory::invoke(owner->getOwner());
        }

//        auto assist = node->getNode().lock();
//        if (assist) {
//            ImGuiID id_assist = (size_t) assist.get();
//            ImGui::BeginChild(id_assist,ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Borders|ImGuiChildFlags_FrameStyle);
//            ImGui::Text("Assist Node");
//            ImGui::Separator();

//            if (core::TaskNode::SPtr task = std::dynamic_pointer_cast<core::TaskNode>(assist)) draw_task(task);
//            else if (core::BaseDataNode::SPtr data = std::dynamic_pointer_cast<core::BaseDataNode>(assist)) draw_data(data);

//            ImGui::EndChild();
//        }

//            visual::drawSelectedNode(node->getNode(),m_widget_node,m_widget_draw);

        ImGui::TreePop();
    }
});

}
