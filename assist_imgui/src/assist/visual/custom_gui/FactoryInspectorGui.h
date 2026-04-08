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

        for (const auto& entry : factories) {
            std::string factoryName = entry.type ? core::helper::NameDecoder::decodeFullClassName(*entry.type) : "UnknownType";
            if (ImGui::TreeNode(factoryName.c_str())) {
                if (entry.ptr) {
                    // Affiche l'arbre du factory
                    ImGui::Text("Factory tree:");
                    drawTree(entry.ptr);

                    // Affiche la liste des types dans le cache
                    ImGui::Separator();

                    if (ImGui::TreeNode("Cached")) {
                        if (! entry.ptr->getCached().empty()) {
                            for (const auto& c : entry.ptr->getCached()) {
                                std::string typeName = core::helper::NameDecoder::decodeFullName(*c);
                                ImGui::BulletText("%s", typeName.c_str());
                            }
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
        if (root->getChilds().empty()) flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

        if (ImGui::TreeNodeEx(name.c_str(), flags)) {
            for (const auto& child : root->getChilds()) {
                drawTree(child);
            }
            if (!root->getChilds().empty()) ImGui::TreePop();
        }
    }
};

} // namespace assist::visual::imgui
