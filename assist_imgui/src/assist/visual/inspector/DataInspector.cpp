#include <assist/visual/inspector/DataInspector.h>

#include <algorithm>
#include <string>
#include <unordered_set>

#include <assist/core/model/BaseData.h>
#include <assist/core/model/BaseLinks.h>
#include <assist/core/model/nodes/BaseNodeContext.h>
#include <assist/visual/imgui.h>
#include <assist/visual/Utils.h>
#include <assist/visual/widget/WidgetFactory.h>

namespace assist::visual {
namespace {

// Preserve a Data's identity across all sources (self, Params, links, proxies).
// In particular, an exported Data must not be drawn twice.
struct DataRows {
    std::unordered_set<core::BaseData*> seen;
    bool any = false;

    void add(core::BaseData* data) {
        if (!data || !seen.insert(data).second) return;
        draw_inspector_data(data);
        any = true;
    }

    void addParams(core::ParamsContainer* container) {
        if (!container) return;
        for (auto* param : container->getParams()) add(param);
    }

    void showEmpty(const char* text) const {
        if (!any) ImGui::TextDisabled("%s", text);
    }
};

} // namespace

void draw_inspector_data(core::BaseData* data) {
    if (!data) return;

    ImGui::PushID(data);
    const float status_width = ImGui::GetFrameHeight();
    bool opened = false;

    if (ImGui::BeginTable("##inspector_data_row", 2,
                          ImGuiTableFlags_SizingStretchProp |
                          ImGuiTableFlags_NoSavedSettings)) {
        ImGui::TableSetupColumn("##name", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("##status", ImGuiTableColumnFlags_WidthFixed, status_width);
        ImGui::TableNextRow(ImGuiTableRowFlags_None, ImGui::GetFrameHeight());

        ImVec4 row_color = ImGui::GetStyleColorVec4(ImGuiCol_Header);
        row_color.w = std::min(row_color.w, 0.34f);
        ImGui::TableSetBgColor(
            ImGuiTableBgTarget_RowBg0,
            ImGui::ColorConvertFloat4ToU32(row_color));

        ImGui::TableSetColumnIndex(0);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.f, 1.f, 1.f, 1.f));
        const char* name = data->getName();
        opened = ImGui::TreeNodeEx(
            "##data",
            ImGuiTreeNodeFlags_OpenOnArrow |
            ImGuiTreeNodeFlags_OpenOnDoubleClick |
            ImGuiTreeNodeFlags_SpanAvailWidth |
            ImGuiTreeNodeFlags_NoTreePushOnOpen,
            "%s", name && *name ? name : "<data>");
        ImGui::PopStyleColor();

        ImGui::TableSetColumnIndex(1);
        draw_save_status_indicator(data);
        ImGui::EndTable();
    }

    ImGui::Dummy(ImVec2(0.0f, 2.0f));

    if (opened) {
        // Never instantiate a possibly expensive widget for a collapsed row.
        ImGui::Indent(ImGui::GetTreeNodeToLabelSpacing());
        ImGui::PushItemWidth(-1.0f);
        if (auto* widget = get_widget(data)) {
            widget->draw();
        } else {
            const std::string value = data->getValueString();
            if (!value.empty()) ImGui::TextWrapped("%s", value.c_str());
            else ImGui::TextDisabled("No widget/value available.");
        }
        ImGui::PopItemWidth();
        ImGui::Unindent(ImGui::GetTreeNodeToLabelSpacing());
    }
    ImGui::PopID();
}

void draw_inspector_params(core::ParamsContainer* container,
                           core::BaseData* self_data) {
    DataRows rows;
    rows.add(self_data);
    rows.addParams(container);
    rows.showEmpty("No Data/Params on this object.");
}

void draw_inspector_node_data(core::BaseNode* node) {
    if (!node) {
        ImGui::TextDisabled("No model selected.");
        return;
    }

    DataRows rows;
    rows.add(dynamic_cast<core::BaseData*>(node));
    rows.addParams(node);

    if (auto* links = dynamic_cast<core::BaseLinkContainer*>(node)) {
        for (auto* data : links->getDataIn()) rows.add(data);
        for (auto* data : links->getDataOut()) rows.add(data);
    }

    if (auto* context = dynamic_cast<core::BaseNodeContext*>(node)) {
        for (auto* proxy : context->inputProxies()) {
            if (proxy) rows.add(dynamic_cast<core::BaseData*>(proxy->getConnectable()));
        }
        for (auto* proxy : context->outputProxies()) {
            if (proxy) rows.add(dynamic_cast<core::BaseData*>(proxy->getConnectable()));
        }
    }

    rows.showEmpty("No Data/Params/DataIn/DataOut on this node.");
}

} // namespace assist::visual
