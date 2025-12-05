#pragma once

#include <memory>
#include <string>
#include <vector>
#include <set>
#include <iostream>

#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/factory/TreeFactory.h>

namespace assist::visual::imgui {

class FactoryInspectorGui : public visual::BaseCustomGUI {
public:
    FactoryInspectorGui() {}


    void drawTree(assist::core::TreeFactoryBase* root) {
        if (!root) return;

        std::string name = core::helper::NameDecoder::decodeFullClassName(root->getType());
        name += " (" + std::to_string(root->getChilds().size()) + " children)";

        if (root->getChilds().empty()) {
            ImGui::TreeNodeEx(name.c_str(),
                              ImGuiTreeNodeFlags_Leaf |
                              ImGuiTreeNodeFlags_NoTreePushOnOpen);
        } else {
            if (ImGui::TreeNode(name.c_str())) {
                for (auto& child : root->getChilds()) {
                    drawTree(child.get());
                }
                ImGui::TreePop();
            }
        }
    }

    void draw(visual::MainWindow*) override {
        // ImGui::Begin("Factory Inspector");

        ImGui::TextWrapped("This panel shows all registered factories (intertype). Click to expand their type hierarchy.");

        const auto& factories = assist::core::TreeFactoryRegistry::get().getFactories();
        if (factories.empty()) {
            ImGui::TextColored(ImVec4(1,0,0,1), "No factories registered yet.");
        }

        for (const auto& entry : factories) {
            std::string factoryName = entry.type ? core::helper::NameDecoder::decodeFullClassName(*entry.type) : "UnknownType";
            if (ImGui::TreeNode(factoryName.c_str())) {
                if (entry.ptr) {
                    // entry.ptr points to the root of this factory's tree
                    drawTree(static_cast<assist::core::TreeFactoryBase*>(entry.ptr));
                } else {
                    ImGui::TextColored(ImVec4(1,0.5,0,1), "Invalid root pointer.");
                }
                ImGui::TreePop();
            }
        }

        // ImGui::End();
    }
};

} // namespace assist::visual::imgui
