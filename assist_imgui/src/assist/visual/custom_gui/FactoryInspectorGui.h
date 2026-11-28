#pragma once

#include <memory>
#include <string>
#include <vector>
#include <set>
#include <iostream>
#include <unordered_map>
#include <typeindex>

#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/factory/TreeFactory.h>

namespace assist::visual::imgui {

class FactoryInspectorGui : public visual::BaseCustomGUI {
public:
    FactoryInspectorGui() {}

    const char* description() const override {
        return "Inspect registered factory handlers, inheritance relationships and cached runtime casts.";
    }

    void draw(visual::MainWindow*) override {
        ImGui::TextWrapped(
            "Registered handler types and cached successful casts. "
            "An inheritance edge alone does not prove that a runtime cast works.");

        const auto& factories = assist::core::TreeFactoryRegistry::get().getFactories();
        if (factories.empty()) {
            ImGui::TextColored(ImVec4(1,0,0,1), "No factories registered yet.");
            return;
        }

        for (const auto& [typeIndex, factoryPtr] : factories) {
            const std::string name = core::helper::NameDecoder::decodeFullName(typeIndex);
            if (!ImGui::TreeNode(name.c_str()))
                continue;
            if (!factoryPtr) {
                ImGui::TextDisabled("Factory unavailable");
                ImGui::TreePop();
                continue;
            }

            const auto resolved = factoryPtr->getResolvedDispatches();
            ImGui::Text("Registered handlers: %zu | Resolved runtime types: %zu",
                        countHandlers(factoryPtr.get()), resolved.size());

            if (ImGui::TreeNode("Registered hierarchy")) {
                for (auto* child : factoryPtr->getChilds())
                    drawTree(child, nullptr);
                ImGui::TreePop();
            }

            if (ImGui::TreeNode("Successful dispatch cache")) {
                if (resolved.empty())
                    ImGui::TextDisabled("No successful runtime dispatch cached");
                for (const auto& item : resolved) {
                    if (!item.runtimeType || !item.handlerType) continue;
                    const auto source = core::helper::NameDecoder::decodeFullName(*item.runtimeType);
                    const auto target = core::helper::NameDecoder::decodeFullName(*item.handlerType);
                    ImGui::BulletText("%s -> %s (pointer offset %+td)",
                                      source.c_str(), target.c_str(), item.offset);
                }
                ImGui::TreePop();
            }
            ImGui::TextDisabled("RTTI edge: registration-time evidence. "
                                "Cache: successful runtime cast.");
            ImGui::TreePop();
        }
    }

private:

    static std::string extractTagName(const std::type_info & type) {
        std::string full = core::helper::NameDecoder::decodeFullName(type);

        // 1. trouver le début des templates
        auto start = full.find('<');
        if (start == std::string::npos) {
            // pas de template → juste clean namespace
            auto pos = full.rfind("::");
            return (pos != std::string::npos) ? full.substr(pos + 2) : full;
        }

        // 2. trouver la fin du premier argument (',' ou '>')
        auto comma = full.find(',', start);
        auto end = full.find('>', start);

        if (end == std::string::npos)
            return full;

        size_t stop = (comma != std::string::npos && comma < end) ? comma : end;

        // 3. extraire le premier template argument
        std::string tag = full.substr(start + 1, stop - start - 1);

        // 4. trim espaces
        auto l = tag.find_first_not_of(" \t");
        auto r = tag.find_last_not_of(" \t");
        if (l != std::string::npos && r != std::string::npos)
            tag = tag.substr(l, r - l + 1);

        // 5. enlever namespace
        auto pos = tag.rfind("::");
        if (pos != std::string::npos)
            tag = tag.substr(pos + 2);

        return tag;
    }

    static std::size_t countHandlers(const assist::core::TreeFactoryBase* node) {
        std::size_t total = 0;
        for (const auto* child : node->getChilds())
            if (child) total += 1 + countHandlers(child);
        return total;
    }

    void drawTree(assist::core::TreeFactoryBase* node,
                  const std::type_info* parent) {
        if (!node) return;
        const bool relationKnown = !parent ||
            core::helper::AbiCast::can_UpCast(node->getType(), *parent);
        std::size_t count = 0;
        for (const auto* child : node->getChilds()) if (child) ++count;
        std::string title = core::helper::NameDecoder::decodeFullName(node->getType());
        title += " (" + std::to_string(count) + " children)";
        if (!relationKnown) title += " [RTTI mismatch]";

        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;
        if (count == 0)
            flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
        ImGui::PushID(node);
        if (ImGui::TreeNodeEx(title.c_str(), flags)) {
            if (!relationKnown)
                ImGui::TextColored(ImVec4(1, 0.45f, 0.2f, 1),
                    "Parent relation cannot currently be confirmed by RTTI");
            for (auto* child : node->getChilds())
                drawTree(child, &node->getType());
            if (count) ImGui::TreePop();
        }
        ImGui::PopID();
    }
};

} // namespace assist::visual::imgui
