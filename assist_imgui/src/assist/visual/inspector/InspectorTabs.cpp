#include <assist/visual/inspector/InspectorTabs.h>
#include <assist/visual/inspector/DataInspector.h>
#include <assist/visual/imgui.h>
#include <assist/visual/widget/WidgetFactory.h>

#include <assist/core/model/nodes/BaseNode.h>
#include <assist/core/model/nodes/DataNode.h>

#include <algorithm>
#include <string>
#include <vector>

namespace assist::visual {
namespace {

std::vector<InspectorOwnerData>& ownerRegistry() {
    static std::vector<InspectorOwnerData> handlers;
    return handlers;
}

struct TabRegistration {
    std::string view_id;
    std::string title;
    InspectorTabVisible visible;
    InspectorTabDraw draw;
};

std::vector<TabRegistration>& registry() {
    static std::vector<TabRegistration> tabs;
    return tabs;
}

void drawLogs(core::BaseNode* node) {
    const auto& log = node->getInternalStream();
    if (log.empty()) {
        ImGui::TextDisabled("No log messages.");
        return;
    }

    // Preserve the selectable, read-only log presentation of VisualFactory.
    std::string content = log;
    ImGui::InputTextMultiline("##InspectorLog", content.data(), content.size() + 1,
                              ImVec2(-1.0f, -1.0f), ImGuiInputTextFlags_ReadOnly);
}

void drawInfo(core::BaseNode* node) {
    const char* description = node->getDescription();
    if (description && *description) ImGui::TextWrapped("%s", description);
    else ImGui::TextDisabled("No description.");
    ImGui::Separator();
    ImGui::Text("Class: %s", node->getClassName().c_str());
    ImGui::Text("Template: %s", node->getTemplateName().c_str());
    ImGui::Text("Namespace: %s", node->getNamespaceName().c_str());

    if (auto* data = dynamic_cast<core::BaseDataNode*>(node)) {
        ImGui::Separator();
        ImGui::Text("Modifications: %zu", static_cast<std::size_t>(data->getNbModification()));
        ImGui::TextWrapped("Default value: %s", data->getDefaultValueString().c_str());
    }
}

} // namespace

int register_inspector_owner_data(InspectorOwnerData handler) {
    if (!handler) return 0;
    ownerRegistry().push_back(handler);
    return static_cast<int>(ownerRegistry().size());
}

void resolve_inspector_owner_data(core::InternalDataOwner* owner,
                                  InspectorContext& context) {
    if (!owner) return;
    for (auto handler : ownerRegistry())
        if (handler(owner, context)) return;
}

int register_inspector_tab(const char* view_id, const char* title,
                           InspectorTabVisible visible, InspectorTabDraw draw) {
    if (!view_id || !*view_id || !title || !*title || !draw) return 0;
    registry().push_back({view_id, title, visible, draw});
    return static_cast<int>(registry().size());
}

void draw_inspector_tabs(const InspectorContext& context) {
    if (!context.model && !context.view_object && !context.data_object) {
        ImGui::TextDisabled("No object selected.");
        return;
    }

    // Stable object identity but a separate ImGui tab bar for each host window.
    ImGui::PushID(context.model ? static_cast<void*>(context.model) :
                  (context.data_object ? context.data_object : context.view_object));
    if (context.model) {
        const char* name = context.model->getName();
        ImGui::TextUnformatted(name && *name ? name : "<unnamed>");
        ImGui::SameLine();
        ImGui::TextDisabled("%s", context.model->getClassName().c_str());
        ImGui::Separator();
    }

    if (!context.model && context.data_object) {
        ImGui::TextUnformatted(context.display_name.c_str());
        ImGui::SameLine();
        ImGui::TextDisabled("%s", context.display_type.c_str());
        ImGui::Separator();
    }

    // Resolve the object's own presentation once. A custom task/component
    // widget is distinct from the individual Data editors listed afterwards.
    // BaseDataNode also resolves here, giving its value editor first place.
    auto* primary_widget = context.model ? get_widget(context.model) : nullptr;

    if (ImGui::BeginTabBar("##SharedInspectorTabs")) {
        if (primary_widget) {
            if (ImGui::BeginTabItem("Widget")) {
                const ImVec2 available = ImGui::GetContentRegionAvail();
                primary_widget->drawInRegion(
                    std::max(1.0f, available.x),
                    std::max(1.0f, available.y));
                ImGui::EndTabItem();
            }
        }
        if (context.model || context.data_object) {
            if (ImGui::BeginTabItem("Data")) {
                if (context.draw_external_data)
                    context.draw_external_data(context.data_object);
                else if (context.model)
                    draw_inspector_node_data(context.model);
                else
                    ImGui::TextDisabled("No Data available.");
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Logs")) {
                if (context.model) drawLogs(context.model);
                else ImGui::TextDisabled("No Assist log stream for this object.");
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Info")) {
                if (context.model) drawInfo(context.model);
                else {
                    ImGui::Text("Name: %s", context.display_name.c_str());
                    ImGui::Text("Class: %s", context.display_type.c_str());
                }
                ImGui::EndTabItem();
            }
        }

        for (const auto& tab : registry()) {
            if (tab.view_id != context.view_id) continue;
            if (tab.visible && !tab.visible(context)) continue;
            if (ImGui::BeginTabItem(tab.title.c_str())) {
                tab.draw(context);
                ImGui::EndTabItem();
            }
        }

        ImGui::EndTabBar();
    }
    ImGui::PopID();
}

} // namespace assist::visual
