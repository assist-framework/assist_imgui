#include <assist/visual/VisualFactory.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <assist/core/model/nodes/BlockNode.h>
#include <assist/visual/imgui.h>
#include <assist/visual/Utils.h>

namespace assist::visual {


// static const char * defaultCharHandler(void * , const std::type_info& t) {
//     std::cerr << "No drawing function for type: " << t.name() << std::endl;
//     return "NO INFO IN FACTORY";
// }

static void defaultActionNode (core::BaseNode * ) {}

static void defaultTabNode (core::BaseNode * ) {}

static void defaultTreeNode(core::BaseNode * node) {
    if (ImGui::TreeNodeEx(node->getName(),ImGuiTreeNodeFlags_DefaultOpen)) {
        for (auto p : node->getParams()) {
            draw_tree_param(p);
        }

        ImGui::TreePop();
    }
}


static void dataTreeView(core::BaseDataNode * data) {
    ImGui::PushID(data);
    if (ImGui::TreeNodeEx(data->getName(),ImGuiTreeNodeFlags_DefaultOpen)) {
        draw_tree_param(data,"value");

        for (auto p : data->getParams()) {
            draw_tree_param(p);
        }

        ImGui::Separator();
        ImGui::Text("ClassName : %s",data->getClassName().c_str());
        if (!data->getTemplateName().empty()) ImGui::Text("TemaplteName : %s",data->getTemplateName().c_str());
        if (!data->getNamespaceName().empty()) ImGui::Text("NameSpaceName : %s",data->getNamespaceName().c_str());

        ImGui::TreePop();
    }
    ImGui::PopID();
}

static void dataTabView(core::BaseDataNode * data) {
    ImGuiID id((long) data);

    ImGui::PushID(id);
    if (ImGui::BeginTabBar(data->getName())) {
        if (ImGui::BeginTabItem("Params")) {
            for (auto p : data->getParams()) {
                draw_tree_param(p);
            }

            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Widget")) {
            auto w = get_widget(data);
            w->draw();
            ImGui::EndTabItem();
        }

        if (! data->getInternalStream().str().empty()) {
            if (ImGui::BeginTabItem("Log")) {
                ImGui::Text("%s",data->getInternalStream().str().c_str());
                ImGui::EndTabItem();
            }
        }

        if (ImGui::BeginTabItem("Info")) {
            ImGui::Text("Info :");
            ImGui::Text("%s",data->getDescription());
            ImGui::Separator();
            ImGui::Text("ClassName : %s",data->getClassName().c_str());
            ImGui::Text("TemaplteName : %s",data->getTemplateName().c_str());
            ImGui::Text("NameSpaceName : %s",data->getNamespaceName().c_str());
            ImGui::Text("N modifications : %ld",data->getNbModification());
            ImGui::Text("Default value : %s",data->getDefaultValueString().c_str());
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
    ImGui::PopID();

}

static void taskTreeView(core::TaskNode * task) {
    ImGui::PushID(task);
    if (ImGui::TreeNodeEx(task->getName(),ImGuiTreeNodeFlags_DefaultOpen)) {
        for (auto p : task->getParams()) {
            //            if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
            //                draw_widget(*it);
            //                ImGui::TreePop();
            //            }
            draw_tree_param(p);
        }

//        ImGui::Text("Inout:");
        for (auto it=task->getLinks().cbegin();it!=task->getLinks().cend();it++) {
            if(auto link = dynamic_cast<core::BaseDataLinkInOut*>(*it))
                draw_tree_param(link);
        }

//        ImGui::Text("DataOut:");
        for (auto it=task->getDataOuts().cbegin();it!=task->getDataOuts().cend();it++) {
            //            if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
            //                draw_widget(*it);
            //                ImGui::TreePop();
            //            }
            draw_tree_param(*it);
        }

        ImGui::Separator();
        ImGui::Text("ClassName : %s",task->getClassName().c_str());
        if (!task->getTemplateName().empty()) ImGui::Text("TemaplteName : %s",task->getTemplateName().c_str());
        if (!task->getNamespaceName().empty()) ImGui::Text("NameSpaceName : %s",task->getNamespaceName().c_str());

        ImGui::TreePop();
    }
    ImGui::PopID();
}

static void taskTabView(core::TaskNode * task) {
    ImGuiID id((long) task);

    ImGui::PushID(id);
    if (ImGui::BeginTabBar(task->getName())) {
        if (ImGui::BeginTabItem("Params")) {
            for (auto p : task->getParams()) {
                draw_tree_param(p);
            }

            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Links")) {
            for (auto it=task->getLinks().cbegin();it!=task->getLinks().cend();it++) {
                if(auto link = dynamic_cast<core::BaseDataLinkInOut*>(*it))
                    draw_tree_param(link);
            }
            
            for (auto it=task->getDataOuts().cbegin();it!=task->getDataOuts().cend();it++) {
                draw_tree_param(*it);
            }

            ImGui::EndTabItem();
        }

        if (! task->getInternalStream().str().empty()) {
            if (ImGui::BeginTabItem("Log")) {
                ImGui::Text("%s",task->getInternalStream().str().c_str());
                ImGui::EndTabItem();
            }
        }

        if (ImGui::BeginTabItem("Info")) {
            ImGui::Text("Info :");
            ImGui::Text("%s",task->getDescription());
            ImGui::Separator();
            ImGui::Text("ClassName : %s",task->getClassName().c_str());
            ImGui::Text("TemaplteName : %s",task->getTemplateName().c_str());
            ImGui::Text("NameSpaceName : %s",task->getNamespaceName().c_str());
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
    ImGui::PopID();
}



static void taskActionView(core::TaskNode * node) {
    if (ImGui::BeginPopup("Node Menu")) {
        ImGui::Text("%s",node->getName());
        ImGui::Separator();

        if (ImGui::TreeNode("Params")) {
            // for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
            //     ImGui::Checkbox()
            // }
            // ActionMenuFactory::draw_as_tree(m_node.lock());
            ImGui::TreePop();

            // for (auto it=node->getInputSignals().cbegin();it!=node->getInputSignals().cend();it++) {
            //     savePinExport(*it,e);
            // }

            // for (auto it=node->getOutputSignals().cbegin();it!=node->getOutputSignals().cend();it++) {
            //     savePinExport(*it,e);
            // }
        }

        ImGui::EndPopup();
    }
}

static void blockTreeView(core::BlockNode * node) {
    ImGuiID id((long) node);

    ImGui::PushID(id);
    if (ImGui::BeginTabBar(node->getName())) {
        if (ImGui::BeginTabItem("Params")) {
            for (auto p : node->getParams()) {
                draw_tree_param(p);
            }

            ImGui::EndTabItem();
        }

        if (! node->getInternalStream().str().empty()) {
            if (ImGui::BeginTabItem("Log")) {
                ImGui::Text("%s",node->getInternalStream().str().c_str());
                ImGui::EndTabItem();
            }
        }

        if (ImGui::BeginTabItem("Info")) {
            ImGui::Text("Info :");
            ImGui::Text("%s",node->getDescription());
            ImGui::Separator();
            ImGui::Text("ClassName : %s",node->getClassName().c_str());
            ImGui::Text("TemaplteName : %s",node->getTemplateName().c_str());
            ImGui::Text("NameSpaceName : %s",node->getNamespaceName().c_str());
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
    ImGui::PopID();
}

static int initialize_menus() {
    ActionMenuFactory::add<core::BaseNode>(&defaultActionNode);
    TabViewFactory::add<core::BaseNode>(&defaultTabNode);
    TreeViewFactory::add<core::BaseNode>(&defaultTreeNode);

    // ActionMenuFactory::add<core::BaseDataNode>(&dataActionView);
    TreeViewFactory::add<core::BaseDataNode>(&dataTreeView);
    TabViewFactory::add<core::BaseDataNode>(&dataTabView);

    ActionMenuFactory::add<core::TaskNode>(&taskActionView);
    TreeViewFactory::add<core::TaskNode>(&taskTreeView);
    TabViewFactory::add<core::TaskNode>(&taskTabView);

    TreeViewFactory::add<core::BlockNode>(&blockTreeView);

    return 0;
}

int init_menu_factory = initialize_menus();

}
