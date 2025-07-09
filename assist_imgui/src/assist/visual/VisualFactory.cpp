#include <assist/visual/VisualFactory.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <assist/visual/imgui.h>
#include <assist/visual/Utils.h>

namespace assist::visual {

int node_tree = TreeViewFactory::add<core::BaseNode>([](core::BaseNode * node) {
    if (ImGui::TreeNodeEx(node->getName(),ImGuiTreeNodeFlags_DefaultOpen)) {
        for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
            draw_tree(*it);
        }

        ImGui::TreePop();
    }
});


int task_tree = TreeViewFactory::add<core::TaskNode>([](core::TaskNode * task) {
    if (ImGui::TreeNodeEx(task->getName(),ImGuiTreeNodeFlags_DefaultOpen)) {
        for (auto it=task->getParams().cbegin();it!=task->getParams().cend();it++) {
//            if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
//                draw_widget(*it);
//                ImGui::TreePop();
//            }
            draw_tree(*it);
        }

        ImGui::Text("Inout:");
        for (auto it=task->getInOutputLinks().cbegin();it!=task->getInOutputLinks().cend();it++) {
            draw_tree(*it);
        }

        ImGui::Text("DataOut:");
        for (auto it=task->getDataOuts().cbegin();it!=task->getDataOuts().cend();it++) {
//            if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
//                draw_widget(*it);
//                ImGui::TreePop();
//            }
            draw_tree(*it);
        }

        ImGui::TreePop();
    }
});

int data_tree = TreeViewFactory::add<core::BaseDataNode>([](core::BaseDataNode * data) {
    if (ImGui::TreeNodeEx(data->getName(),ImGuiTreeNodeFlags_DefaultOpen)) {
        core::BaseDataNode::SPtr node_sptr = std::dynamic_pointer_cast<core::BaseDataNode>(core::Context::getRootContext()->getNode(data).lock());

        draw_tree(node_sptr,"value");

        for (auto it=data->getParams().cbegin();it!=data->getParams().cend();it++) {
            draw_tree(*it);
        }

        ImGui::TreePop();
    }
});


int action_node = ActionMenuFactory::add<core::BaseNode>([](core::BaseNode * node) {

});

int tab_node = TabViewFactory::add<core::BaseNode>([](core::BaseNode * node) {

});



static void draw_task_as_tab(core::TaskNode * task) {
    ImGuiID id((long) task);

    ImGui::PushID(id);
    if (ImGui::BeginTabBar(task->getName())) {
        if (ImGui::BeginTabItem("Params")) {
            for (auto it=task->getParams().cbegin();it!=task->getParams().cend();it++) {
                draw_tree(*it);
            }

            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Links")) {
            for (auto it=task->getInOutputLinks().cbegin();it!=task->getInOutputLinks().cend();it++) {
                draw_tree(*it);
            }

            for (auto it=task->getDataOuts().cbegin();it!=task->getDataOuts().cend();it++) {
                draw_tree(*it);
            }

            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Info")) {
            ImGui::Text("Info :");
            ImGui::Text("%s",task->getInternalStream().str().c_str());
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
    ImGui::PopID();
}

int task_view = visual::TabViewFactory::add<core::TaskNode>(&draw_task_as_tab);



}
