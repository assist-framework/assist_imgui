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

    void draw(visual::MainWindow*) override {
        ImGui::TextWrapped("This panel shows all registered factories (intertype). Click to expand their type hierarchy.");

        const auto& factories = assist::core::TreeFactoryRegistry::get().getFactories();
        if (factories.empty()) {
            ImGui::TextColored(ImVec4(1,0,0,1), "No factories registered yet.");
            return;
        }

        for (const auto& [typeIndex, factoryPtr] : factories) {

            std::string factoryName = extractTagName(factoryPtr->getType());

            if (ImGui::TreeNode(factoryName.c_str())) {

                if (factoryPtr) {
                    ImGui::Text("Factory tree:");
                    drawTree(factoryPtr.get());

                    ImGui::Separator();

                    if (ImGui::TreeNode("Cached")) {
                        if (!factoryPtr->getCached().empty()) {
                            for (const auto& c : factoryPtr->getCached()) {
                                std::string typeName = core::helper::NameDecoder::decodeFullName(*c);
                                ImGui::BulletText("%s", typeName.c_str());
                            }
                        } else {
                            ImGui::TextDisabled("Empty");
                        }
                        ImGui::TreePop();
                    }

                } else {
                    ImGui::TextColored(ImVec4(1,0.5,0,1), "Invalid root pointer.");
                }

                ImGui::TreePop();
            }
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

    void drawTree(assist::core::TreeFactoryBase* root) {
        if (!root) return;

        unsigned sz = 0;
        for (const auto & c : root->getChilds()) {
            if (c) sz++;
        }

        std::string name = core::helper::NameDecoder::decodeFullClassName(root->getType());
        name += " (" + std::to_string(sz) + " children)";
        if (root->hasHandler()) name += " [H]";

        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;
        if (root->getChilds().empty())
            flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

        if (ImGui::TreeNodeEx(name.c_str(), flags)) {
            for (const auto& child : root->getChilds()) {
                drawTree(child);
            }
            if (!root->getChilds().empty()) ImGui::TreePop();
        }
    }
};

} // namespace assist::visual::imgui
