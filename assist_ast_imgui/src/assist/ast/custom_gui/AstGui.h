#pragma once

#include <assist/visual/imgui.h>
#include <string>
#include <assist/ast/AstElement.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/model/Context.h>
#include <assist/core/helper/NameDecoder.h>
#include <assist/ast/AstParser.h>
#include <assist/core/helper/FileRepository.h>

namespace assist::visual {

class AstGui : public BaseCustomGUI {
public:
    AstGui() {
        m_width_left = 0;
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
        auto options = core::Context::getRootContext()->internalData().get_or_create<ast::AstWriteOptions>();

        bool incremental = options->m_write_incremental_model;
        if (ImGui::Checkbox("Incremental",&incremental)) {
            options->m_write_incremental_model = incremental;
        }

        if (m_width_left == 0) {
            m_width_left = ImGui::GetContentRegionAvail().x * 0.5;
        }

        auto root_loaded = options->m_loaded_model;
        auto root_saved = ast::AstRootElement::create();
        ast::AstSaveFactory::invoke(core::Context::getRootContext(),root_saved.get());
        if (incremental) ast::AstParserRegistry::increment(root_loaded,root_saved);


        float left = ImGui::GetContentRegionAvail().x - m_width_left;
        visual::Splitter("##XML_Splitter", true, 4.0f, &m_width_left, &left, 200.0f, 100.0f);

        ImGui::BeginChild("XML_LOADED", ImVec2(m_width_left,ImGui::GetContentRegionAvail().y-5),false,ImGuiWindowFlags_HorizontalScrollbar);
            drawAst(root_loaded.get(),root_saved.get());
        ImGui::EndChild();
        ImGui::SameLine();
        ImGui::BeginChild("XML_LOADED_CURRENT", ImVec2(left, ImGui::GetContentRegionAvail().y-5),false,ImGuiWindowFlags_HorizontalScrollbar);

        auto p = ast::AstParserRegistry::getParserByFilename(core::helper::FileRepository::getScenePath());
        if (!p) ImGui::Text("Cannot find parser for scene %s",core::helper::FileRepository::getScenePath().c_str());
        else {
            std::stringstream ss;
            p->write(ss,root_saved.get());
            ImGui::Text("%s",ss.str().c_str());
        }

        ImGui::EndChild();
    }

    void draw_view_tab() {
        auto options = core::Context::getRootContext()->internalData().get_or_create<ast::AstWriteOptions>();

        if (m_width_left == 0) {
            m_width_left = ImGui::GetContentRegionAvail().x * 0.5;
        }

        auto root_loaded = options->m_loaded_view;
        auto root_saved = ast::AstInternalDataElement::create();
        ast::AstSaveFactory::invoke(&core::Context::getRootContext()->internalData(),root_saved.get());

        float left = ImGui::GetContentRegionAvail().x - m_width_left;
        visual::Splitter("##XML_Splitter", true, 4.0f, &m_width_left, &left, 200.0f, 100.0f);

        ImGui::BeginChild("XML_LOADED", ImVec2(m_width_left,ImGui::GetContentRegionAvail().y-5),false,ImGuiWindowFlags_HorizontalScrollbar);
            drawAst(root_loaded.get(),root_saved.get());
        ImGui::EndChild();
        ImGui::SameLine();
        ImGui::BeginChild("XML_LOADED_CURRENT", ImVec2(left, ImGui::GetContentRegionAvail().y-5),false,ImGuiWindowFlags_HorizontalScrollbar);

        auto p = ast::AstParserRegistry::getParserByExt(".view");
        if (!p) ImGui::Text("Cannot find parser for ext .view");
        else {
            std::stringstream ss;
            p->write(ss,root_saved.get());
            ImGui::Text("%s",ss.str().c_str());
        }

        ImGui::EndChild();
    }

private:
    ImVec4 bindColor(const void* bind) const {
        static ImVec4 BIND_OK   = ImVec4(0.4f, 0.85f, 0.4f, 1.0f); // vert
        static ImVec4 BIND_KO   = ImVec4(0.9f, 0.3f, 0.3f, 1.0f);  // rouge

        return bind ? BIND_OK : BIND_KO;
    }

//    void showBindTooltip(const void* bind) const {
//        if (!bind)
//            return;

//        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
//            ImGui::BeginTooltip();
//            ImGui::Text("Bind address:");
//            ImGui::Separator();
////            std::string type = core::helper::NameDecoder::decodeFullName(bind->getTypeInfo());
////            ImGui::Text("%s",type.c_str());
//            ImGui::Text("0x%p",bind);
//            ImGui::EndTooltip();
//        }
//    }

    void drawAst(ast::AstElement* loaded,ast::AstElement* saved) {
        if (!loaded || !saved) return;

        drawAst(loaded);


//        static ImVec4 XML_GRAY = ImVec4(0.75f, 0.75f, 0.75f, 1.0f);

//        ImVec4 nodeColor = bindColor(node->getBind());

//        // Check if node has real children
//        bool hasChildren = node->hasChilds();

//        // Hidden label, visible TreeNode
//        std::string treeId = "##node_" + std::to_string((uintptr_t)node);

//        bool opened = false;
//        if (hasChildren) {
//            opened = ImGui::TreeNodeEx(treeId.c_str(),ImGuiTreeNodeFlags_DefaultOpen);
//        } else {
//            // Leaf node (no arrow)
//            ImGui::TreeNodeEx(
//                treeId.c_str(),
//                ImGuiTreeNodeFlags_Leaf |
//                ImGuiTreeNodeFlags_NoTreePushOnOpen);
//        }

//        ImGui::SameLine(0, 0);

//        // ---- <Node ... /> or <Node ...> ----
//        ImGui::TextColored(XML_GRAY, "<");
//        ImGui::SameLine(0, 0);

//        ImGui::TextColored(nodeColor, "%s", node->Value().c_str());
//        showBindTooltip(node->getBind());
//        ImGui::SameLine(0, 0);

//        // Attributes
//        for (auto attr : node->attributes(true)) {
//            if (!attr) continue;

//            ImVec4 attrColor = bindColor(attr->getBind());

//            ImGui::TextColored(XML_GRAY, " ");
//            ImGui::SameLine(0, 0);

//            ImGui::TextColored(attrColor, "%s", attr->Value().c_str());
//            showBindTooltip(attr->getBind());
//            ImGui::SameLine(0, 0);

//            ImGui::TextColored(XML_GRAY, "=\"%s\"", attr->get().c_str());
//            ImGui::SameLine(0, 0);
//        }

//        if (!hasChildren) {
//            ImGui::TextColored(XML_GRAY, " />");
//            return;
//        } else {
//            ImGui::TextColored(XML_GRAY, ">");
//        }

//        // ---- Children ----
//        if (opened) {

//            for (auto child : node->all_childs(true)) {
//                if (auto comment = dynamic_cast<ast::AstCommentElement*>(child)) {
//                    ImGui::Indent();
//                    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),"<!-- %s -->",comment->Value().c_str());
//                    ImGui::Unindent();
//                } else if (dynamic_cast<treeio::NewLineTreeElement*>(child)) {
//                    ImGui::Indent();
//                    ImGui::Text(" ");
//                    ImGui::Unindent();
//                } else if (auto node = dynamic_cast<treeio::TreeElement*>(child)) {
//                    drawNode(node);
//                }
//            }

//            // ---- </Node> ----
////            ImGui::Indent();
//            ImGui::TextColored(XML_GRAY, "</");
//            ImGui::SameLine(0, 0);
//            ImGui::TextColored(nodeColor, "%s", node->Value().c_str());
//            ImGui::SameLine(0, 0);
//            ImGui::TextColored(XML_GRAY, ">");
////            ImGui::Unindent();

//            ImGui::TreePop();
//        }
    }

    void drawAst(ast::AstElement* element)
    {
        if (!element)
            return;

        ImGui::PushID((int)(uintptr_t)element);

        if (auto root = dynamic_cast<ast::AstRootElement*>(element))
            drawRoot(root);
        else if (auto node = dynamic_cast<ast::AstNodeElement*>(element))
            drawNode(node);
        else
            drawElement(element);

        ImGui::PopID();
    }


    void drawAttributes(ast::AstParamContainer* container)
    {
        const auto& attributes = container->getAttributes();

        if (attributes.empty())
            return;

        if (ImGui::TreeNode("Attributes"))
        {
            for (const auto& [key, attr] : attributes)
            {
                bool hasDetails =
                    attr->hasValue() ||
                    attr->hasInProxyExport() ||
                    attr->hasOutProxyExport() ||
                    !attr->getConnectionPaths().empty() ||
                    !attr->getInMultiplexExport().empty() ||
                    !attr->getOutMultiplexExport().empty();

                if (hasDetails)
                {
                    if (ImGui::TreeNode(key.c_str()))
                    {
                        if (attr->hasValue())
                        {
                            ImGui::BulletText("Value: %s",
                                              attr->getValue().c_str());
                        }

                        if (attr->hasInProxyExport())
                        {
                            ImGui::BulletText("Proxy In: %s",
                                              attr->getInProxyExport().c_str());
                        }

                        if (attr->hasOutProxyExport())
                        {
                            ImGui::BulletText("Proxy Out: %s",
                                              attr->getOutProxyExport().c_str());
                        }

                        const auto& connections = attr->getConnectionPaths();
                        if (!connections.empty())
                        {
                            if (ImGui::TreeNode("Connections"))
                            {
                                for (const auto& c : connections)
                                {
                                    ImGui::BulletText("%s",c.c_str());
                                }
                                ImGui::TreePop();
                            }
                        }

                        const auto& multiplexIn = attr->getInMultiplexExport();
                        if (!multiplexIn.empty())
                        {
                            if (ImGui::TreeNode("Multiplex In"))
                            {
                                for (const auto& m : multiplexIn)
                                {
                                    ImGui::BulletText("%s", m.c_str());
                                }
                                ImGui::TreePop();
                            }
                        }

                        const auto& multiplexOut = attr->getOutMultiplexExport();
                        if (!multiplexOut.empty())
                        {
                            if (ImGui::TreeNode("Multiplex Out"))
                            {
                                for (const auto& m : multiplexOut)
                                {
                                    ImGui::BulletText("%s", m.c_str());
                                }
                                ImGui::TreePop();
                            }
                        }

                        ImGui::TreePop();
                    }
                }
                else
                {
                    ImGui::BulletText("%s", key.c_str());
                }
            }

            ImGui::TreePop();
        }
    }

    void drawNode(ast::AstNodeElement* node) {
        bool hasChildren =
            !node->getAttributes().empty() ||
            !node->getChilds().empty();

        ImGuiTreeNodeFlags flags =
            hasChildren ? 0 :
            ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

        bool opened = ImGui::TreeNodeEx(node->getClassName().c_str(), flags);

        if (!hasChildren)
            return;

        if (opened)
        {
            drawAttributes(node);

            for (auto& child : node->getChilds())
                drawAst(child.get());

            ImGui::TreePop();
        }
    }

    void drawRoot(ast::AstRootElement* root) {
        bool hasChildren =
            !root->getAttributes().empty() ||
            !root->getPlugins().empty() ||
            !root->getChilds().empty();

        ImGuiTreeNodeFlags flags =
            hasChildren ? 0 :
            ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

        bool opened = ImGui::TreeNodeEx("Root", flags);

        if (!hasChildren)
            return;

        if (opened)
        {
            drawAttributes(root);

            if (!root->getPlugins().empty())
            {
                if (ImGui::TreeNode("Plugins"))
                {
                    for (auto& plugin : root->getPlugins())
                        ImGui::BulletText("%s", plugin.c_str());

                    ImGui::TreePop();
                }
            }

            for (auto& child : root->getChilds())
                drawAst(child.get());

            ImGui::TreePop();
        }
    }

    void drawElement(ast::AstElement * element)
    {

        // -----------------------------
        // Section
        // -----------------------------
        if (auto section = dynamic_cast<ast::AstSectionElement *>(element))
        {
            bool opened = ImGui::TreeNode("Section");

            if (opened)
            {
                for (auto & child : section->getChilds())
                {
                    drawAst(child.get());
                }

                ImGui::TreePop();
            }

            return;
        }



        // -----------------------------
        // Comment
        // -----------------------------
        if (auto comment = dynamic_cast<ast::AstCommentElement *>(element))
        {
            ImGui::TextColored(
                ImVec4(0.5f,0.5f,0.5f,1.0f),
                "// comment"
            );

            return;
        }



        // -----------------------------
        // Unknown
        // -----------------------------
        ImGui::Text(
            "Unknown AST element : %s",
            element->getTypeInfo().name()
        );
    }

private:
    float m_width_left;
};

} // namespace assist::visual
