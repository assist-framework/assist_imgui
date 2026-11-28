#pragma once

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
#include <assist/core/model/Base.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/widget/WidgetFactory.h>

namespace assist::visual {

class InternalDataViewer : public BaseCustomGUI {
    struct Component { std::string path; core::BaseNode* node; };
    struct Owner { std::string label; core::InternalDataOwner* data; };
public:
    const char* description() const override {
        return "Browse components and inspect the internal data attached to each component, pin and task.";
    }

    void draw(MainWindow*) override {
        ImGui::TextDisabled("%s", description());
        std::vector<Component> components;
        collect(core::RootContext::getRootContext(), "", components);
        auto current = std::find_if(components.begin(), components.end(),
            [this](const Component& c) { return c.path == m_path; });
        if (current == components.end()) { m_path.clear(); m_selected = nullptr; }

        ImGui::Text("%zu components", components.size());
        ImGui::SameLine();
        ImGui::SetNextItemWidth(250);
        ImGui::InputTextWithHint("##filter", "Filter components", m_filter, sizeof(m_filter));
        const float browserHeight = std::max(160.0f, ImGui::GetContentRegionAvail().y * 0.62f);
        if (ImGui::BeginTable("##browser", 2, ImGuiTableFlags_Resizable | ImGuiTableFlags_BordersInnerV,
                              ImVec2(0, browserHeight))) {
            ImGui::TableSetupColumn("Components", ImGuiTableColumnFlags_WidthStretch, 0.4f);
            ImGui::TableSetupColumn("Internal data", ImGuiTableColumnFlags_WidthStretch, 0.6f);
            ImGui::TableHeadersRow();
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::BeginChild("##components", ImVec2(0, 0));
            for (const auto& c : components) {
                if (lower(c.path).find(lower(m_filter)) == std::string::npos) continue;
                ImGui::PushID(c.node);
                if (ImGui::Selectable(c.path.c_str(), m_path == c.path)) {
                    m_path = c.path;
                    m_selected = nullptr;
                }
                ImGui::PopID();
            }
            ImGui::EndChild();
            ImGui::TableSetColumnIndex(1);
            ImGui::BeginChild("##data", ImVec2(0, 0));
            if (current == components.end()) {
                ImGui::TextDisabled("Select a component.");
            } else {
                std::vector<Owner> owners;
                collectOwners(current->node, owners);
                bool valid = false;
                if (ImGui::BeginTable("##entries", 3, ImGuiTableFlags_Resizable |
                                      ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerH)) {
                    ImGui::TableSetupColumn("Owner");
                    ImGui::TableSetupColumn("Type");
                    ImGui::TableSetupColumn("Parameters");
                    ImGui::TableHeadersRow();
                    for (const auto& owner : owners) {
                        for (auto it = owner.data->internalData().cbegin();
                             it != owner.data->internalData().cend(); ++it) {
                            auto* data = it->second.get();
                            valid |= (data == m_selected);
                            ImGui::PushID(data);
                            ImGui::TableNextRow();
                            ImGui::TableSetColumnIndex(0);
                            ImGui::TextUnformatted(owner.label.c_str());
                            ImGui::TableSetColumnIndex(1);
                            if (ImGui::Selectable(data->getClassName().c_str(), m_selected == data,
                                                   ImGuiSelectableFlags_SpanAllColumns)) {
                                m_selected = data;
                                valid = true;
                            }
                            ImGui::TableSetColumnIndex(2);
                            unsigned count = 0;
                            for (auto* p : data->getParams()) { (void)p; ++count; }
                            ImGui::Text("%u", count);
                            ImGui::PopID();
                        }
                    }
                    ImGui::EndTable();
                }
                if (!valid) m_selected = nullptr;
                if (std::all_of(owners.begin(), owners.end(), [](const Owner& o) {
                        return o.data->internalData().size() == 0; }))
                    ImGui::TextDisabled("No internal data created for this component.");
            }
            ImGui::EndChild();
            ImGui::EndTable();
        }
        if (m_selected) {
            ImGui::Separator();
            ImGui::TextUnformatted(m_selected->getClassName().c_str());
            ImGui::BeginChild("##details", ImVec2(0, 0));
            for (auto* p : m_selected->getParams()) {
                ImGui::PushID(p);
                ImGui::TextUnformatted(p->getName());
                if (auto* widget = get_widget(p)) widget->draw();
                ImGui::PopID();
            }
            ImGui::EndChild();
        }
    }
private:
    static std::string lower(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return s;
    }
    static void collect(core::ContainerContext* context, const std::string& prefix,
                        std::vector<Component>& out) {
        for (auto* node : context->getNodes()) {
            const std::string path = prefix + "/" + node->getName();
            out.push_back({path, node});
            if (auto* child = dynamic_cast<core::ContainerContext*>(node)) collect(child, path, out);
        }
    }
    static void collectOwners(core::BaseNode* node, std::vector<Owner>& out) {
        out.push_back({"Component", node});
        for (auto* p : node->getParams()) out.push_back({std::string("Parameter: ") + p->getName(), p});
        for (auto* l : node->getLinks()) out.push_back({std::string("Link: ") + l->getName(), l});
        if (auto* tasks = dynamic_cast<core::TaskNode*>(node))
            for (auto* task : tasks->getTasks()) {
                out.push_back({"Task", task});
                for (auto* signal : task->getOutputSignals())
                    out.push_back({std::string("Output signal: ") + signal->getName(), signal});
            }
    }
    char m_filter[256] = {};
    std::string m_path;
    core::InternalData* m_selected = nullptr;
};

}
