#pragma once

#include <algorithm>
#include <memory>
#include <string>
#include <vector>
#include <assist/core/model/Base.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/widget/WidgetFactory.h>

namespace assist::visual {

class WidgetInspector : public BaseCustomGUI {
    struct Source {
        std::string path;
        core::BaseData* data;
    };
    struct Pane {
        // A leaf has no children. A split may be vertical (left/right) or horizontal (top/bottom).
        std::unique_ptr<Pane> first, second;
        bool vertical = true;
        float ratio = 0.5f;
        std::string source;
    };
public:
    const char* description() const override {
        return "Arrange live scene widgets in resizable horizontal and vertical panes.";
    }

    void draw(MainWindow*) override {
        std::vector<Source> sources;
        collect(core::RootContext::getRootContext(), "", sources);
        ImGui::TextDisabled("Choose a widget in each pane; split panes to monitor several values.");
        render(m_root, ImGui::GetContentRegionAvail(), sources);
    }
private:
    static void collect(core::ContainerContext* context, const std::string& prefix,
                        std::vector<Source>& out) {
        for (auto* node : context->getNodes()) {
            const std::string path = prefix + "/" + node->getName();
            if (auto* data = dynamic_cast<core::BaseDataNode*>(node))
                out.push_back({path + " / value [data node]", data});
            for (auto* param : node->getParams())
                out.push_back({path + " / " + param->getName() + " [parameter]", param});
            for (auto* input : node->getDataIn())
                out.push_back({path + " / " + input->getName() + " [data input]", input});
            for (auto* output : node->getDataOut())
                out.push_back({path + " / " + output->getName() + " [data output]", output});
            if (auto* child = dynamic_cast<core::ContainerContext*>(node))
                collect(child, path, out);
        }
    }
    static void split(Pane& pane, bool vertical) {
        pane.first = std::make_unique<Pane>();
        pane.second = std::make_unique<Pane>();
        pane.first->source = pane.source;
        pane.source.clear();
        pane.vertical = vertical;
        pane.ratio = 0.5f;
    }
    void render(Pane& pane, ImVec2 size, const std::vector<Source>& sources) {
        size.x = std::max(1.0f, size.x);
        size.y = std::max(1.0f, size.y);
        ImGui::PushID(&pane);
        if (pane.first && pane.second) {
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
            constexpr float divider = 6.0f;
            const float extent = (pane.vertical ? size.x : size.y) - divider;
            const float firstSize = std::max(30.0f, extent * pane.ratio);
            const float secondSize = std::max(30.0f, extent - firstSize);
            if (pane.vertical) {
                ImGui::BeginChild("##first", ImVec2(firstSize, size.y), true);
                render(*pane.first, ImGui::GetContentRegionAvail(), sources);
                ImGui::EndChild();
                ImGui::SameLine(0, 0);
                ImGui::InvisibleButton("##split", ImVec2(divider, size.y));
                ImGui::GetWindowDrawList()->AddRectFilled(
                    ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                    ImGui::GetColorU32(ImGui::IsItemHovered() ? ImGuiCol_HeaderHovered : ImGuiCol_Separator));
                if (ImGui::IsItemActive() && extent > 60.0f)
                    pane.ratio = std::clamp(pane.ratio + ImGui::GetIO().MouseDelta.x / extent, 0.1f, 0.9f);
                ImGui::SameLine(0, 0);
                ImGui::BeginChild("##second", ImVec2(secondSize, size.y), true);
                render(*pane.second, ImGui::GetContentRegionAvail(), sources);
                ImGui::EndChild();
            } else {
                ImGui::BeginChild("##first", ImVec2(size.x, firstSize), true);
                render(*pane.first, ImGui::GetContentRegionAvail(), sources);
                ImGui::EndChild();
                ImGui::InvisibleButton("##split", ImVec2(size.x, divider));
                ImGui::GetWindowDrawList()->AddRectFilled(
                    ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                    ImGui::GetColorU32(ImGui::IsItemHovered() ? ImGuiCol_HeaderHovered : ImGuiCol_Separator));
                if (ImGui::IsItemActive() && extent > 60.0f)
                    pane.ratio = std::clamp(pane.ratio + ImGui::GetIO().MouseDelta.y / extent, 0.1f, 0.9f);
                ImGui::BeginChild("##second", ImVec2(size.x, secondSize), true);
                render(*pane.second, ImGui::GetContentRegionAvail(), sources);
                ImGui::EndChild();
            }
            if (ImGui::BeginPopupContextItem("##split_menu")) {
                if (ImGui::MenuItem("Keep first pane")) {
                    Pane replacement = std::move(*pane.first);
                    pane = std::move(replacement);
                }
                if (ImGui::MenuItem("Keep second pane")) {
                    Pane replacement = std::move(*pane.second);
                    pane = std::move(replacement);
                }
                ImGui::EndPopup();
            }
            ImGui::PopStyleVar();
        } else {
            ImGui::BeginChild("##leaf", size, true);
            if (ImGui::Button(pane.source.empty() ? "Choose widget" : "Change widget"))
                ImGui::OpenPopup("##sources");
            ImGui::SameLine(0, 12.0f);
            if (ImGui::SmallButton("Split left/right")) split(pane, true);
            ImGui::SameLine(0, 12.0f);
            if (ImGui::SmallButton("Split top/bottom")) split(pane, false);
            if (!pane.source.empty()) ImGui::TextDisabled("%s", pane.source.c_str());
            if (ImGui::BeginPopup("##sources")) {
                ImGui::SetNextItemWidth(280);
                ImGui::InputTextWithHint("##source_filter", "Filter scene widgets", m_filter, sizeof(m_filter));
                ImGui::BeginChild("##source_list", ImVec2(380, 300));
                for (const auto& source : sources) {
                    if (std::string(source.path).find(m_filter) == std::string::npos) continue;
                    if (ImGui::Selectable(source.path.c_str())) {
                        pane.source = source.path;
                        ImGui::CloseCurrentPopup();
                    }
                }
                ImGui::EndChild();
                ImGui::EndPopup();
            }
            if (!pane.source.empty()) {
                const auto it = std::find_if(sources.begin(), sources.end(),
                    [&pane](const Source& source) { return source.path == pane.source; });
                if (it == sources.end()) ImGui::TextDisabled("Widget no longer exists in this scene.");
                else if (auto* widget = get_widget(it->data)) {
                    ImGui::Separator();
                    widget->draw();
                } else {
                    ImGui::Separator();
                    ImGui::TextWrapped("%s", it->data->getValueString().c_str());
                }
            }
            ImGui::EndChild();
        }
        ImGui::PopID();
    }
    Pane m_root;
    char m_filter[256] = {};
};

}
