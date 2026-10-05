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

// static void defaultActionNode (core::BaseNode * ) {}

static void drawNodeLog(core::BaseNode * node) {
    const auto & log = node->getInternalStream();
    if (log.empty()) {
        ImGui::TextDisabled("No log messages.");
        return;
    }

    // BaseNode::sout and BaseNode::serr both feed getInternalStream(), with
    // their INFO/ERROR prefixes preserved. A read-only multiline input keeps
    // the text selectable/copyable without allowing the UI to mutate the log.
    std::string selectableLog = log;
    ImGui::InputTextMultiline("##BaseNodeLog",
                              selectableLog.data(),
                              selectableLog.size() + 1,
                              ImVec2(-1.0f, -1.0f),
                              ImGuiInputTextFlags_ReadOnly);
}

static void drawNodeLogTab(core::BaseNode * node) {
    if (ImGui::BeginTabItem("Logs")) {
        drawNodeLog(node);
        ImGui::EndTabItem();
    }
}

static void defaultTabNode (core::BaseNode * node) {
    ImGui::PushID(node);
    if (ImGui::BeginTabBar("##BaseNodePopupTabs")) {
        drawNodeLogTab(node);
        ImGui::EndTabBar();
    }
    ImGui::PopID();
}

static void drawDefaultTreeNode(core::BaseNode * node) {
    if (ImGui::TreeNodeEx(node->getName(),ImGuiTreeNodeFlags_DefaultOpen)) {
        for (auto p : node->getParams()) {
            draw_tree_param(p);
        }

        ImGui::Separator();

        if (auto sc = dynamic_cast<core::SignalContainer*>(node)) {
            for (auto s : sc->getSignals()) {
                draw_tree_signal(s);
            }
        }

        ImGui::TreePop();
    }
}

static void defaultTreeNode(core::BaseNode * node) {
    ImGui::PushID(node);
    if (ImGui::BeginTabBar("##BaseNodeInspectorTabs")) {
        if (ImGui::BeginTabItem("Params")) {
            drawDefaultTreeNode(node);
            ImGui::EndTabItem();
        }
        drawNodeLogTab(node);
        ImGui::EndTabBar();
    }
    ImGui::PopID();
}

static void drawDataTreeView(core::BaseDataNode * data) {
    if (ImGui::TreeNodeEx(data->getName(),ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Text("ClassName : %s",data->getClassName().c_str());
        if (!data->getTemplateName().empty()) ImGui::Text("TemaplteName : %s",data->getTemplateName().c_str());
        if (!data->getNamespaceName().empty()) ImGui::Text("NameSpaceName : %s",data->getNamespaceName().c_str());
        ImGui::Separator();

        draw_tree_param(data,"value");

        for (auto p : data->getParams()) {
            draw_tree_param(p);
        }

        ImGui::TreePop();
    }
}

static void dataTreeView(core::BaseDataNode * data) {
    ImGui::PushID(data);
    if (ImGui::BeginTabBar("##DataNodeInspectorTabs")) {
        if (ImGui::BeginTabItem("Params")) {
            drawDataTreeView(data);
            ImGui::EndTabItem();
        }
        drawNodeLogTab(data);
        ImGui::EndTabBar();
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

        drawNodeLogTab(data);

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

static void drawTaskTreeView(core::TaskNode * task) {
    if (ImGui::TreeNodeEx(task->getName(),ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Text("ClassName : %s",task->getClassName().c_str());
        if (!task->getTemplateName().empty()) ImGui::Text("TemaplteName : %s",task->getTemplateName().c_str());
        if (!task->getNamespaceName().empty()) ImGui::Text("NameSpaceName : %s",task->getNamespaceName().c_str());
        ImGui::Separator();

        for (auto p : task->getParams()) {
            draw_tree_param(p);
        }

        for (auto link : task->getInOutputLinks()) {
            draw_tree_param(link);
        }

        for (auto it=task->getDataIn().cbegin();it!=task->getDataIn().cend();it++) {
            draw_tree_param(*it);
        }

        for (auto it=task->getDataOut().cbegin();it!=task->getDataOut().cend();it++) {
            draw_tree_param(*it);
        }

        ImGui::TreePop();
    }
}

static void taskTreeView(core::TaskNode * task) {
    ImGui::PushID(task);
    if (ImGui::BeginTabBar("##TaskNodeInspectorTabs")) {
        if (ImGui::BeginTabItem("Params")) {
            drawTaskTreeView(task);
            ImGui::EndTabItem();
        }
        drawNodeLogTab(task);
        ImGui::EndTabBar();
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
            for (auto link : task->getInOutputLinks()) {
                draw_tree_param(link);
            }
            
            for (auto it=task->getDataIn().cbegin();it!=task->getDataIn().cend();it++) {
                draw_tree_param(*it);
            }

            for (auto it=task->getDataOut().cbegin();it!=task->getDataOut().cend();it++) {
                draw_tree_param(*it);
            }

            ImGui::EndTabItem();
        }

        drawNodeLogTab(task);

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

        drawNodeLogTab(node);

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
    // ActionMenuFactory::add<core::BaseNode>(&defaultActionNode);
    TabViewFactory::add<core::BaseNode>(&defaultTabNode);
    TreeViewFactory::add<core::BaseNode>(&defaultTreeNode);

    // ActionMenuFactory::add<core::BaseDataNode>(&dataActionView);
    TreeViewFactory::add<core::BaseDataNode>(&dataTreeView);
    TabViewFactory::add<core::BaseDataNode>(&dataTabView);

    // ActionMenuFactory::add<core::TaskNode>(&taskActionView);
    TreeViewFactory::add<core::TaskNode>(&taskTreeView);
    TabViewFactory::add<core::TaskNode>(&taskTabView);

    TreeViewFactory::add<core::BlockNode>(&blockTreeView);

    return 0;
}

int init_menu_factory = initialize_menus();

}
