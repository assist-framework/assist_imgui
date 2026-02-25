#pragma once

#include <assist/visual/imgui.h>
#include <string>
#include <sstream>
#include <map>

#include <assist/xml/TreeElement.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/model/Context.h>
#include <assist/core/helper/NameDecoder.h>
#include <assist/xml/XmlLoader.h>

namespace assist::visual {

class XMLLoadSaveGui : public BaseCustomGUI {
public:
    XMLLoadSaveGui() {
        m_width_left = 0;
//        m_incremental = true;
    }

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

            for (const xml::XmlLoader::Loader & l : loaders) {
                if (!l.getLoaded()) continue;


                if (ImGui::BeginTabItem(l.getName().c_str())) {
                    ImGui::Checkbox("Incremental",&l.get_incremental_save());
                    if (m_width_left == 0) {
                        m_width_left = ImGui::GetContentRegionAvail().x * 0.5;
                    }

                    float left = ImGui::GetContentRegionAvail().x - m_width_left;
                    visual::Splitter("##XML_Splitter", true, 4.0f, &m_width_left, &left, 200.0f, 100.0f);

                    ImGui::BeginChild("XML_LOADED", ImVec2(m_width_left,ImGui::GetContentRegionAvail().y-5),false,ImGuiWindowFlags_HorizontalScrollbar);
                        drawNode(l.getLoaded().get());
                    ImGui::EndChild();
                    ImGui::SameLine();
                    ImGui::BeginChild("XML_LOADED_CURRENT", ImVec2(left, ImGui::GetContentRegionAvail().y-5),false,ImGuiWindowFlags_HorizontalScrollbar);
//                        if (m_incremental) {
//                            auto merged = xml::XmlLoader::incremental_save(l.getLoaded(),l.internal_save());
//                            drawNode(merged.get());
//                        } else {
                            drawNode(l.internal_save().get());
//                        }
                    ImGui::EndChild();

                    ImGui::EndTabItem();


                }
            }

            ImGui::EndTabBar();
        }


    }

private:
//    bool m_incremsental;

    ImVec4 bindColor(const void* bind) const {
        static ImVec4 BIND_OK   = ImVec4(0.4f, 0.85f, 0.4f, 1.0f); // vert
        static ImVec4 BIND_KO   = ImVec4(0.9f, 0.3f, 0.3f, 1.0f);  // rouge

        return bind ? BIND_OK : BIND_KO;
    }

    void showBindTooltip(const void* bind) const
    {
        if (!bind)
            return;

        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
            ImGui::BeginTooltip();
            ImGui::Text("Bind address:");
            ImGui::Separator();
//            std::string type = core::helper::NameDecoder::decodeFullName(bind->getTypeInfo());
//            ImGui::Text("%s",type.c_str());
            ImGui::Text("0x%p",bind);
            ImGui::EndTooltip();
        }
    }

    void drawNode(xml::TreeElement* node)
    {
        if (!node) return;

        static ImVec4 XML_GRAY = ImVec4(0.75f, 0.75f, 0.75f, 1.0f);

        ImVec4 nodeColor = bindColor(node->getBind());

        // Check if node has real children
        bool hasChildren = node->hasChilds();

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
        showBindTooltip(node->getBind());
        ImGui::SameLine(0, 0);

        // Attributes
        for (auto attr : node->attributes(true)) {
            if (!attr) continue;

            ImVec4 attrColor = bindColor(attr->getBind());

            ImGui::TextColored(XML_GRAY, " ");
            ImGui::SameLine(0, 0);

            ImGui::TextColored(attrColor, "%s", attr->Value().c_str());
            showBindTooltip(attr->getBind());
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
                if (auto comment = dynamic_cast<xml::CommentTreeElement*>(child)) {
                    ImGui::Indent();
                    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),"<!-- %s -->",comment->Value().c_str());
                    ImGui::Unindent();
                } else if (dynamic_cast<xml::NewLineTreeElement*>(child)) {
                    ImGui::Indent();
                    ImGui::Text(" ");
                    ImGui::Unindent();
                } else if (auto node = dynamic_cast<xml::TreeElement*>(child)) {
                    drawNode(node);
                }
            }

            // ---- </Node> ----
//            ImGui::Indent();
            ImGui::TextColored(XML_GRAY, "</");
            ImGui::SameLine(0, 0);
            ImGui::TextColored(nodeColor, "%s", node->Value().c_str());
            ImGui::SameLine(0, 0);
            ImGui::TextColored(XML_GRAY, ">");
//            ImGui::Unindent();

            ImGui::TreePop();
        }
    }

private:
    float m_width_left;
};

} // namespace assist::visual
