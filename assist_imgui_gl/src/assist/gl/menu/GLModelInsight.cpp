#include <assist/gl/menu/GLModelInsight.h>
#include <assist/gl/GLMenu.h>

namespace assist::gl {

int GLModelInsightInt = GLMenu::addMenu<GLModelInsight>(0);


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

void draw_task(core::TaskNode::SPtr task) {
    for (auto p : task->getParams()) {
        drawParam(task.get(), p);
    }
}

void draw_data(core::BaseDataNode::SPtr data) {
    ImGui::PushID(data.get());
    ImGui::BeginChild("##DataChild",ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Borders);
    ImGui::Text("Value");

    auto widget = visual::get_widget(data.get());
    if (widget) widget->draw();

    ImGui::EndChild();
    ImGui::PopID();

    for (auto p : data->getParams()) {
        drawParam(data.get(), p);
    }
}


int draw_tree_fact = visual::TreeViewFactory::add<gl::BaseVisualModel>([](gl::BaseVisualModel * node) {
    std::string name = node->getClassName() + " visual model";
    if (ImGui::TreeNodeEx(name.c_str(),ImGuiTreeNodeFlags_DefaultOpen)) {
//        if (ImGui::TreeNode(node->getFullName().c_str())) {

        ImGuiID id = (size_t) node;
        ImGui::BeginChild(id,ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Borders|ImGuiChildFlags_FrameStyle);
        ImGui::Text("VisualParams");
        ImGui::Separator();
        for (auto p : node->getParams()) {
            drawParam(node, p);
        }
        ImGui::EndChild();
        ImGui::TreePop();
    }

    if (auto o = dynamic_cast<OwnerVisualModel*>(node)) {
        ImGui::Separator();
        visual::TreeViewFactory::invoke(o->getOwner());
    }
});

}
