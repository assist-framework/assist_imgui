#include <assist/visual/VisualFactory.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <iostream>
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
//            if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
//                draw_widget(*it);
//                ImGui::TreePop();
//            }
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

}
