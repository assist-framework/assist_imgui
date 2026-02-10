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

    ImVec4 bindColor(const core::Base* bind) const {
        static ImVec4 BIND_OK   = ImVec4(0.4f, 0.85f, 0.4f, 1.0f); // vert
        static ImVec4 BIND_KO   = ImVec4(0.9f, 0.3f, 0.3f, 1.0f);  // rouge

        return bind ? BIND_OK : BIND_KO;
    }

    void drawNode(xml::TreeElement* node)
    {
        if (!node) return;

        static ImVec4 XML_GRAY = ImVec4(0.75f, 0.75f, 0.75f, 1.0f);

        ImVec4 nodeColor = bindColor(node->getBind());

        // Check if node has real children
        bool hasChildren = false;
        for (auto c : node->all_childs(true)) {
            if (!dynamic_cast<xml::NewLineTreeElement*>(c)) {
                hasChildren = true;
                break;
            }
        }

        // Hidden label, visible TreeNode
        std::string treeId = "##node_" + std::to_string((uintptr_t)node);

        bool opened = false;
        if (hasChildren) {
            opened = ImGui::TreeNodeEx(
                treeId.c_str(),
                ImGuiTreeNodeFlags_DefaultOpen);
        } else {
            // Leaf node (no arrow)
            ImGui::TreeNodeEx(
                treeId.c_str(),
                ImGuiTreeNodeFlags_Leaf |
                ImGuiTreeNodeFlags_NoTreePushOnOpen);
        }

        ImGui::SameLine(0, 0);

        // ---- <Node ... /> or <Node ...> ----
        ImGui::TextColored(XML_GRAY, "<");
        ImGui::SameLine(0, 0);

        ImGui::TextColored(nodeColor, "%s", node->Value().c_str());
        ImGui::SameLine(0, 0);

        // Attributes
        for (auto attr : node->attributes(true)) {
            if (!attr) continue;

            ImVec4 attrColor = bindColor(attr->getBind());

            ImGui::TextColored(XML_GRAY, " ");
            ImGui::SameLine(0, 0);

            ImGui::TextColored(attrColor, "%s", attr->Value().c_str());
            ImGui::SameLine(0, 0);

            ImGui::TextColored(XML_GRAY, "=\"%s\"", attr->get().c_str());
            ImGui::SameLine(0, 0);
        }

        if (!hasChildren) {
            ImGui::TextColored(XML_GRAY, " />");
            return;
        } else {
            ImGui::TextColored(XML_GRAY, ">");
        }

        // ---- Children ----
        if (opened) {
            for (auto child : node->all_childs(true)) {

                if (auto comment =
                        dynamic_cast<xml::CommentTreeElement*>(child)) {

                    ImGui::Indent();
                    ImGui::TextColored(
                        ImVec4(0.6f, 0.6f, 0.6f, 1),
                        "<!-- %s -->",
                        comment->Value().c_str());
                    ImGui::Unindent();

                } else if (dynamic_cast<xml::NewLineTreeElement*>(child)) {
                    continue;
                } else {
                    drawNode(child);
                }
            }

            // ---- </Node> ----
            ImGui::Indent();
            ImGui::TextColored(XML_GRAY, "</");
            ImGui::SameLine(0, 0);
            ImGui::TextColored(nodeColor, "%s", node->Value().c_str());
            ImGui::SameLine(0, 0);
            ImGui::TextColored(XML_GRAY, ">");
            ImGui::Unindent();

            ImGui::TreePop();
        }
    }




//    void drawBind(core::Base * bind) {
//        if (!bind) {
//            ImGui::TextColored(ImVec4(1,0,0,1), "[No Bind]");
//            return;
//        }

//        auto base = reinterpret_cast<core::Base*>(bind);
//        const std::type_info & t = base->getTypeInfo();
//        std::string typeName =
//            core::helper::NameDecoder::decodeClassName(t);

//        ImGui::Text("[0x%p %s]", bind, typeName.c_str());
//    }


//    void drawNode(xml::TreeElement * node) {
//        if (!node) return;

//        if (ImGui::TreeNodeEx(
//                (void*)node,
//                ImGuiTreeNodeFlags_DefaultOpen,
//                "%s", node->Value().c_str())) {

//            ImGui::SameLine();
//            drawBind(node->getBind());

//            // Attributs
//            for (auto attr : node->attributes(true)) {
//                if (!attr) continue;

//                std::string attrLine =
//                    "[Attr] " + attr->Value() + " = " + attr->get();

//                ImGui::Text("%s", attrLine.c_str());
//                ImGui::SameLine();
//                drawBind(attr->getBind());
//            }

//            // Enfants
//            for (auto child : node->all_childs(true)) {
//                if (auto textChild =
//                        dynamic_cast<xml::NewLineTreeElement*>(child)) {

//                    ImGui::TextColored(
//                        ImVec4(0.65f, 0.65f, 0.65f, 1.0f),
//                        "[NewLine]");

//                    ImGui::SameLine();
//                    drawBind(textChild->getBind());

//                } else if (auto commentChild =
//                        dynamic_cast<xml::CommentTreeElement*>(child)) {

//                    ImGui::TextColored(
//                        ImVec4(0.55f, 0.55f, 0.55f, 1.0f),
//                        "[Comment] %s",
//                        commentChild->Value().c_str());

//                    ImGui::SameLine();
//                    drawBind(commentChild->getBind());

//                } else {
//                    drawNode(child);
//                }
//            }

//            ImGui::TreePop();
//        }
//    }
};

} // namespace assist::visual
