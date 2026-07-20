#pragma once

#include <assist/visual/imgui.h>
#include <string>
#include <assist/treeio/TreeElement.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/model/Context.h>
#include <assist/core/helper/NameDecoder.h>
#include <assist/treeio/TreeIOParser.h>

namespace assist::visual {

class TreeIOLoadSaveGui : public BaseCustomGUI {
public:
    TreeIOLoadSaveGui() {
        m_width_left = 0;
//        m_incremental = true;
    }

    virtual void draw(MainWindow *) override {
        if (ImGui::BeginTabBar("##XMLLoadersTabs",ImGuiTabBarFlags_Reorderable | ImGuiTabBarFlags_AutoSelectNewTabs)) {
            if (ImGui::BeginTabItem("model")) {
                draw_model_tab();
                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("view")) {
                draw_view_tab();
                ImGui::EndTabItem();
            }

            ImGui::EndTabBar();
        }
    }

    void draw_model_tab() {
        auto options = core::Context::getRootContext()->internalData().get_or_create<treeio::TreeIOWriteOptions>();

        bool inc = options->m_write_incremental_model;
        if (ImGui::Checkbox("Incremental",&inc)) {
            //set incremental;
            options->m_write_incremental_model = inc;
        }

        if (m_width_left == 0) {
            m_width_left = ImGui::GetContentRegionAvail().x * 0.5;
        }

        float left = ImGui::GetContentRegionAvail().x - m_width_left;
        visual::Splitter("##XML_Splitter", true, 4.0f, &m_width_left, &left, 200.0f, 100.0f);

        ImGui::BeginChild("XML_LOADED", ImVec2(m_width_left,ImGui::GetContentRegionAvail().y-5),false,ImGuiWindowFlags_HorizontalScrollbar);
        drawNode(options->m_loaded_model.get());
        ImGui::EndChild();
        ImGui::SameLine();
        ImGui::BeginChild("XML_LOADED_CURRENT", ImVec2(left, ImGui::GetContentRegionAvail().y-5),false,ImGuiWindowFlags_HorizontalScrollbar);

        auto new_root = treeio::RootTreeElement::create("Node");
        if (treeio::TreeIOSaveFactory::invoke(core::Context::getRootContext(),new_root.get())) {
            if(inc) {
                auto inc_root = treeio::TreeIOParserRegistry::make_incremental(options->m_loaded_model,
                                                                               new_root);
                drawNode(inc_root.get());
            } else {
                drawNode(new_root.get());
            }
        }
        ImGui::EndChild();
    }

    void draw_view_tab() {
        auto options = core::Context::getRootContext()->internalData().get_or_create<treeio::TreeIOWriteOptions>();

        if (m_width_left == 0) {
            m_width_left = ImGui::GetContentRegionAvail().x * 0.5;
        }

        float left = ImGui::GetContentRegionAvail().x - m_width_left;
        visual::Splitter("##XML_Splitter", true, 4.0f, &m_width_left, &left, 200.0f, 100.0f);

        ImGui::BeginChild("XML_LOADED", ImVec2(m_width_left,ImGui::GetContentRegionAvail().y-5),false,ImGuiWindowFlags_HorizontalScrollbar);
        drawNode(options->m_loaded_view.get());
        ImGui::EndChild();
        ImGui::SameLine();
        ImGui::BeginChild("XML_LOADED_CURRENT", ImVec2(left, ImGui::GetContentRegionAvail().y-5),false,ImGuiWindowFlags_HorizontalScrollbar);
        //                        if (m_incremental) {
        //                            auto merged = xml::XmlLoader::incremental_save(l.getLoaded(),l.internal_save());
        //                            drawNode(merged.get());
        //                        } else {

        auto new_root = treeio::RootTreeElement::create("Node");
        if (treeio::TreeIOSaveFactory::invoke(&core::Context::getRootContext()->internalData(),new_root.get())) {
            drawNode(new_root.get());
        }
        ImGui::EndChild();
    }

private:
//    bool m_incremsental;

    ImVec4 bindColor(const void* bind) const {
        static ImVec4 BIND_OK   = ImVec4(0.4f, 0.85f, 0.4f, 1.0f); // vert
        static ImVec4 BIND_KO   = ImVec4(0.9f, 0.3f, 0.3f, 1.0f);  // rouge

        return bind ? BIND_OK : BIND_KO;
    }

    void showBindTooltip(const void* bind) const {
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

    void drawNode(treeio::TreeElement* node) {
        if (!node) return;

        static ImVec4 XML_GRAY = ImVec4(0.75f, 0.75f, 0.75f, 1.0f);

        ImVec4 nodeColor = bindColor(node->getBind());

        // Check if node has real children
        bool hasChildren = node->hasChilds();

        // Hidden label, visible TreeNode
        std::string treeId = "##node_" + std::to_string((uintptr_t)node);

        bool opened = false;
        if (hasChildren) {
            opened = ImGui::TreeNodeEx(treeId.c_str(),ImGuiTreeNodeFlags_DefaultOpen);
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
                if (auto comment = dynamic_cast<treeio::CommentTreeElement*>(child)) {
                    ImGui::Indent();
                    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),"<!-- %s -->",comment->Value().c_str());
                    ImGui::Unindent();
                } else if (dynamic_cast<treeio::NewLineTreeElement*>(child)) {
                    ImGui::Indent();
                    ImGui::Text(" ");
                    ImGui::Unindent();
                } else if (auto node = dynamic_cast<treeio::TreeElement*>(child)) {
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
