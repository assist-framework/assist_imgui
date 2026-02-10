#pragma once

#include <assist/visual/imgui.h>
#include <string>
#include <sstream>
#include <map>

#include <assist/xml/TreeElement.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/Context.h>
#include <assist/core/helper/NameDecoder.h>
#include <assist/xml/XmlLoader.h>

namespace assist::visual {

class XMLLoadSaveGui : public BaseCustomGUI {
public:
    XMLLoadSaveGui() {}

    virtual void draw(MainWindow *) override {
        auto loader = core::Context::getRootContext()
                          ->internalData()
                          .get<xml::XmlLoader>();

        if (!loader) {
            ImGui::TextColored(ImVec4(1,0,0,1),
                "No XmlLoader in context");
            return;
        }

        const auto & loaders = loader->getLoaders();

        if (loaders.empty()) {
            ImGui::TextColored(ImVec4(1,0.6f,0,1),
                "No XML document loaded");
            return;
        }

        if (ImGui::BeginTabBar("##XMLLoadersTabs",
                ImGuiTabBarFlags_Reorderable |
                ImGuiTabBarFlags_AutoSelectNewTabs)) {

            for (const auto & l : loaders) {
                if (!l.getLoaded()) continue;

                if (ImGui::BeginTabItem(l.getName().c_str())) {
                    drawNode(l.getLoaded().get());
                    ImGui::EndTabItem();
                }
            }

            ImGui::EndTabBar();
        }
    }

private:

    void drawBind(core::Base * bind) {
        if (!bind) {
            ImGui::TextColored(ImVec4(1,0,0,1), "[No Bind]");
            return;
        }

        auto base = reinterpret_cast<core::Base*>(bind);
        const std::type_info & t = base->getTypeInfo();
        std::string typeName =
            core::helper::NameDecoder::decodeClassName(t);

        ImGui::Text("[0x%p %s]", bind, typeName.c_str());
    }

    void drawNode(xml::TreeElement * node) {
        if (!node) return;

        if (ImGui::TreeNodeEx(
                (void*)node,
                ImGuiTreeNodeFlags_DefaultOpen,
                "%s", node->Value().c_str())) {

            ImGui::SameLine();
            drawBind(node->getBind());

            // Attributs
            for (auto attr : node->attributes(true)) {
                if (!attr) continue;

                std::string attrLine =
                    "[Attr] " + attr->Value() + " = " + attr->get();

                ImGui::Text("%s", attrLine.c_str());
                ImGui::SameLine();
                drawBind(attr->getBind());
            }

            // Enfants
            for (auto child : node->all_childs(true)) {
                if (auto textChild =
                        dynamic_cast<xml::NewLineTreeElement*>(child)) {

                    ImGui::TextColored(
                        ImVec4(0.65f, 0.65f, 0.65f, 1.0f),
                        "[NewLine]");

                    ImGui::SameLine();
                    drawBind(textChild->getBind());

                } else if (auto commentChild =
                        dynamic_cast<xml::CommentTreeElement*>(child)) {

                    ImGui::TextColored(
                        ImVec4(0.55f, 0.55f, 0.55f, 1.0f),
                        "[Comment] %s",
                        commentChild->Value().c_str());

                    ImGui::SameLine();
                    drawBind(commentChild->getBind());

                } else {
                    drawNode(child);
                }
            }

            ImGui::TreePop();
        }
    }
};

} // namespace assist::visual
