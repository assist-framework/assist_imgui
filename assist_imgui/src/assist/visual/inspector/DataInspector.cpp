#include <assist/visual/inspector/DataInspector.h>

#include <algorithm>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_set>

#include <assist/core/model/BaseData.h>
#include <assist/core/model/BaseLinks.h>
#include <assist/core/model/nodes/BaseNodeContext.h>
#include <assist/visual/imgui.h>
#include <assist/visual/Utils.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/visual/window/MainWindow.h>

namespace assist::visual {
namespace {

// The Data may disappear while its floating window stays open. The Allocator
// deletion notification closes that window before the Data becomes stale.
class DataPopupState final : public core::Base {
public:
    explicit DataPopupState(core::BaseData* data)
        : m_data(data), m_allocator(dynamic_cast<core::Allocator*>(data)) {
        if (m_allocator)
            m_allocator->add_delete_callback(this, [this]() {
                m_data = nullptr;
                m_allocator = nullptr;
            });
    }
    ~DataPopupState() override {
        if (m_allocator) m_allocator->del_delete_callback(this);
    }
    bool observable() const { return m_allocator != nullptr; }
    core::BaseData* get() const { return m_data; }
private:
    core::BaseData* m_data;
    core::Allocator* m_allocator;
};

void drawDataValue(core::BaseData* data) {
    if (auto* widget = get_widget(data)) widget->draw();
    else {
        const std::string value = data->getValueString();
        if (!value.empty()) ImGui::TextWrapped("%s", value.c_str());
        else ImGui::TextDisabled("No widget/value available.");
    }
}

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

void open_data_inspector_popup(core::BaseData* data) {
    if (!data) return;
    auto* window = MainWindow::getActiveWindow();
    if (!window) return;
    auto state = std::make_shared<DataPopupState>(data);
    // Never retain a raw pointer to a Data that cannot report destruction.
    if (!state->observable()) return;

    const std::string title = std::string(data->getName()) + "##DataInspector_" +
                              std::to_string(reinterpret_cast<std::uintptr_t>(data));
    window->addPopupWidget([state]() {
        auto* live = state->get();
        if (!live) return false;
        ImGui::TextUnformatted(live->getName());
        ImGui::SameLine();
        draw_save_status_indicator(live);
        ImGui::Separator();
        ImGui::PushItemWidth(-1.0f);
        drawDataValue(live);
        ImGui::PopItemWidth();
        return true;
    }, title);
}

void draw_inspector_data(core::BaseData* data) {
    if (!data) return;

    ImGui::PushID(data);
    const float status_width = ImGui::GetFrameHeight();
    bool opened = false;
    bool open_popup = false;

    if (ImGui::BeginTable("##inspector_data_row", 3,
                          ImGuiTableFlags_SizingStretchProp |
                          ImGuiTableFlags_NoSavedSettings)) {
        ImGui::TableSetupColumn("##name", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("##popup", ImGuiTableColumnFlags_WidthFixed, status_width);
        ImGui::TableSetupColumn("##status", ImGuiTableColumnFlags_WidthFixed, status_width);
        ImGui::TableNextRow(ImGuiTableRowFlags_None, ImGui::GetFrameHeight());

        ImGui::TableSetColumnIndex(0);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.f, 1.f, 1.f, 1.f));
        // No persistent or hovered background highlight on Data rows.
        ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.f, 0.f, 0.f, 0.f));
        ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.f, 0.f, 0.f, 0.f));
        ImGui::PushStyleColor(ImGuiCol_HeaderActive, ImVec4(0.f, 0.f, 0.f, 0.f));
        const char* name = data->getName();
        opened = ImGui::TreeNodeEx(
            "##data",
            ImGuiTreeNodeFlags_OpenOnArrow |
            ImGuiTreeNodeFlags_SpanAvailWidth |
            ImGuiTreeNodeFlags_NoTreePushOnOpen,
            "%s", name && *name ? name : "<data>");
        // The [] button is the sole inspector-row popup action.
        ImGui::PopStyleColor(4);

        ImGui::TableSetColumnIndex(1);
        if (ImGui::SmallButton("[]")) open_popup = true;
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal))
            ImGui::SetTooltip("Open this Data in a floating window");
        ImGui::TableSetColumnIndex(2);
        draw_save_status_indicator(data);
        ImGui::EndTable();
    }

    if (open_popup) open_data_inspector_popup(data);
    ImGui::Dummy(ImVec2(0.0f, 2.0f));

    if (opened) {
        ImGui::Indent(ImGui::GetTreeNodeToLabelSpacing());
        // ImGui's window storage keeps a separate manual height for every Data
        // and host, without changing node-editor canvas geometry.
        const ImGuiID height_id = ImGui::GetID("##DataValueFrameHeight");
        ImGuiStorage* storage = ImGui::GetStateStorage();
        const float manual_height = storage->GetFloat(height_id, 0.0f);
        const bool auto_height = manual_height <= 0.0f;
        const ImGuiChildFlags flags = ImGuiChildFlags_Borders |
            (auto_height ? ImGuiChildFlags_AutoResizeY : ImGuiChildFlags_None);
        if (ImGui::BeginChild("##DataValueFrame",
                              ImVec2(0.0f, auto_height ? 0.0f : manual_height), flags)) {
            ImGui::PushItemWidth(-1.0f);
            drawDataValue(data);
            ImGui::PopItemWidth();
        }
        ImGui::EndChild();
        const float current_height = ImGui::GetItemRectSize().y;

        // A dedicated grip works even inside nested auto-sizing windows.
        // Double-clicking the grip resets the height to the widget's content.
        ImGui::InvisibleButton("##DataValueResizeY",
                               ImVec2(std::max(1.0f, ImGui::GetContentRegionAvail().x), 9.0f));
        const bool hovered = ImGui::IsItemHovered();
        const bool active = ImGui::IsItemActive();
        if (hovered || active) ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeNS);
        if (hovered && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
            storage->SetFloat(height_id, 0.0f);
        } else if (active && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 0.0f)) {
            const float dy = ImGui::GetIO().MouseDelta.y;
            if (dy != 0.0f) {
                storage->SetFloat(height_id, std::max(60.0f,
                    (auto_height ? current_height : manual_height) + dy));
            }
        }
        const ImVec2 grip_min = ImGui::GetItemRectMin();
        const ImVec2 grip_max = ImGui::GetItemRectMax();
        const float cx = (grip_min.x + grip_max.x) * 0.5f;
        const float cy = (grip_min.y + grip_max.y) * 0.5f;
        ImGui::GetWindowDrawList()->AddLine(
            ImVec2(cx - 15.0f, cy), ImVec2(cx + 15.0f, cy),
            ImGui::GetColorU32(hovered || active ? ImGuiCol_Text : ImGuiCol_TextDisabled));
        if (hovered && !ImGui::IsMouseDown(ImGuiMouseButton_Left))
            ImGui::SetTooltip("Drag vertically to resize; double-click to fit content");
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
