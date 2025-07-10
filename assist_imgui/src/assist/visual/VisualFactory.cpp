#include <assist/visual/VisualFactory.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <assist/visual/imgui.h>
#include <assist/visual/Utils.h>

namespace assist::visual {

static void defaultVoidHandler(void * , const std::type_info& t) {
    std::cerr << "No drawing function for type: " << t.name() << std::endl;
}

// static const char * defaultCharHandler(void * , const std::type_info& t) {
//     std::cerr << "No drawing function for type: " << t.name() << std::endl;
//     return "NO INFO IN FACTORY";
// }

// static void defaultActionNode (core::BaseNode * ) {}

static void defaultTabNode (core::BaseNode * ) {}

static void defaultTreeNode(core::BaseNode * node) {
    if (ImGui::TreeNodeEx(node->getName(),ImGuiTreeNodeFlags_DefaultOpen)) {
        for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
            draw_tree(*it);
        }

        ImGui::TreePop();
    }
}


static void dataTreeView(core::BaseDataNode * data) {
    if (ImGui::TreeNodeEx(data->getName(),ImGuiTreeNodeFlags_DefaultOpen)) {
        core::BaseDataNode::SPtr node_sptr = std::dynamic_pointer_cast<core::BaseDataNode>(core::Context::getRootContext()->getNode(data).lock());

        draw_tree(node_sptr,"value");

        for (auto it=data->getParams().cbegin();it!=data->getParams().cend();it++) {
            draw_tree(*it);
        }

        ImGui::TreePop();
    }
}

static void dataTabView(core::BaseDataNode * data) {
    ImGuiID id((long) data);

    ImGui::PushID(id);
    if (ImGui::BeginTabBar(data->getName())) {
        if (ImGui::BeginTabItem("Params")) {
            for (auto it=data->getParams().cbegin();it!=data->getParams().cend();it++) {
                draw_tree(*it);
            }

            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Widget")) {
            // auto w = get_widget(data);


            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Info")) {
            ImGui::Text("Info :");
            ImGui::Text("%s",data->getInternalStream().str().c_str());
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
    ImGui::PopID();

}

static void taskTreeView(core::TaskNode * task) {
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
}

static void taskTabView(core::TaskNode * task) {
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



// static void taskActionView(core::TaskNode * node) {
//     if (ImGui::BeginPopup("Node Menu")) {
//         ImGui::Text("%s",node->getName());
//         ImGui::Separator();

//         if (ImGui::TreeNode("Params")) {
//             // for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
//             //     ImGui::Checkbox()
//             // }
//             // ActionMenuFactory::draw_as_tree(m_node.lock());
//             ImGui::TreePop();

//             // for (auto it=node->getInOutputLinks().cbegin();it!=node->getInOutputLinks().cend();it++) {
//             //     savePinExport(*it,e);
//             // }

//             // for (auto it=node->getInputLinks().cbegin();it!=node->getInputLinks().cend();it++) {
//             //     savePinExport(*it,e);
//             // }

//             // for (auto it=node->getOutputLinks().cbegin();it!=node->getOutputLinks().cend();it++) {
//             //     savePinExport(*it,e);
//             // }

//             // for (auto it=node->getDataListInput().cbegin();it!=node->getDataListInput().cend();it++) {
//             //     savePinExport(*it,e);
//             // }

//             // for (auto it=node->getInputSignals().cbegin();it!=node->getInputSignals().cend();it++) {
//             //     savePinExport(*it,e);
//             // }

//             // for (auto it=node->getOutputSignals().cbegin();it!=node->getOutputSignals().cend();it++) {
//             //     savePinExport(*it,e);
//             // }
//         }

//         ImGui::EndPopup();
//     }
// }

static int initialize_menus() {
    ActionMenuFactory::setDefaultHandler(&defaultVoidHandler);
    TabViewFactory::setDefaultHandler(&defaultVoidHandler);
    TreeViewFactory::setDefaultHandler(&defaultVoidHandler);
    // InfoFactory::setDefaultHandler(&defaultCharHandler);


    // ActionMenuFactory::add<core::BaseNode>(&defaultActionNode);
    TabViewFactory::add<core::BaseNode>(&defaultTabNode);
    TreeViewFactory::add<core::BaseNode>(&defaultTreeNode);

    // ActionMenuFactory::add<core::BaseDataNode>(&dataActionView);
    TreeViewFactory::add<core::BaseDataNode>(&dataTreeView);
    TabViewFactory::add<core::BaseDataNode>(&dataTabView);

    // ActionMenuFactory::add<core::TaskNode>(&taskActionView);
    TreeViewFactory::add<core::TaskNode>(&taskTreeView);
    TabViewFactory::add<core::TaskNode>(&taskTabView);

    return 0;
}

int init_menu_factory = initialize_menus();

}
