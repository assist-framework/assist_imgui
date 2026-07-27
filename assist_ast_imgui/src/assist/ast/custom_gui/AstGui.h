#pragma once

#include <assist/visual/imgui.h>
#include <string>
#include <assist/ast/AstElement.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/model/Context.h>
#include <assist/core/helper/NameDecoder.h>
#include <assist/ast/AstParser.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/ast/AstSaveStatus.h>
#include <assist/visual/Utils.h>

namespace assist::visual {

class AstGui : public BaseCustomGUI {
public:
    AstGui() {
        m_width_left = 0;
        m_selected_parser = 0;
        m_model_parser = NULL;        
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
        enum class ModelView {
            Loaded = 0,
            Saved,
            Incremental
        };

        static ModelView modelView = ModelView::Loaded;

        auto options = core::Context::getRootContext()->internalData().get_or_create<ast::AstWriteOptions>();

        int view = static_cast<int>(modelView);

        ImGui::TextUnformatted("Display:");
        ImGui::SameLine();
        ImGui::RadioButton("Loaded", &view, static_cast<int>(ModelView::Loaded));
        ImGui::SameLine();
        ImGui::RadioButton("Saved", &view, static_cast<int>(ModelView::Saved));
        ImGui::SameLine();
        ImGui::RadioButton("Incremental", &view, static_cast<int>(ModelView::Incremental));

        modelView = static_cast<ModelView>(view);
        options->m_write_incremental_model = (modelView == ModelView::Incremental);

        ImGui::SameLine();

        auto parser_names = ast::AstParserRegistry::getRegisteredParsers();

        if (m_model_parser == nullptr) {
            m_model_parser = ast::AstParserRegistry::getParserByFilename(core::helper::FileRepository::getScenePath());
            if (m_model_parser) {
                for (m_selected_parser = 0;m_selected_parser<parser_names.size();m_selected_parser++) {
                    if (parser_names[m_selected_parser] == m_model_parser->getName()) break;
                }
            }
        }

        if (comboSelection(parser_names, m_selected_parser, "Parser")) {
            m_model_parser = ast::AstParserRegistry::getParserByName(parser_names[m_selected_parser]);
        }

        if (m_width_left == 0) {
            m_width_left = ImGui::GetContentRegionAvail().x * 0.5f;
        }

        auto root_loaded = options->m_loaded_model;

        auto root_saved = ast::AstRootElement::create();
        ast::AstSaveFactory::invoke(core::Context::getRootContext(), root_saved.get());
        auto root_incremental = ast::AstParserRegistry::increment(root_loaded, root_saved);

        ast::AstRootElement* root_to_draw = nullptr;

        switch(modelView)
        {
        case ModelView::Loaded:
            root_to_draw = root_loaded.get();
            break;


        case ModelView::Saved:
            root_to_draw = root_saved.get();
            break;


        case ModelView::Incremental:
            root_to_draw = root_incremental.get();
            break;
        }

        float left = ImGui::GetContentRegionAvail().x - m_width_left;
        visual::Splitter("##XML_Splitter", true, 4.0f, &m_width_left, &left, 200.0f, 100.0f);

        ImGui::BeginChild(
            "XML_AST",
            ImVec2(m_width_left, ImGui::GetContentRegionAvail().y - 5),
            false,
            ImGuiWindowFlags_HorizontalScrollbar);

        if (root_to_draw) {
            drawAst(root_to_draw);
        }

        ImGui::EndChild();

        ImGui::SameLine();

        ImGui::BeginChild(
            "XML_TEXT",
            ImVec2(left, ImGui::GetContentRegionAvail().y - 5),
            false,
            ImGuiWindowFlags_HorizontalScrollbar);

        if (!m_model_parser) {
            ImGui::Text("Cannot find parser for scene %s",
                        core::helper::FileRepository::getScenePath().c_str());
        } else {
            std::stringstream ss;
            m_model_parser->write(ss, root_to_draw);

            static std::string text;
            text = ss.str();

            ImGui::InputTextMultiline(
                "##XML_TEXT_CONTENT",
                text.data(),
                text.size() + 1,
                ImVec2(-FLT_MIN, -FLT_MIN),
                ImGuiInputTextFlags_ReadOnly
                );
        }

        ImGui::EndChild();
    }

    void draw_view_tab() {
        if (m_width_left == 0) {
            m_width_left = ImGui::GetContentRegionAvail().x * 0.5;
        }

        // auto root_saved = ast::AstInternalDataContainer::create();
        // ast::AstSaveFactory::invoke(&core::Context::getRootContext()->internalData(),root_saved.get());
        auto root_saved = core::Context::getRootContext()->internalData().get_or_create<ast::AstWriteOptions>()->m_loaded_view;

        float left = ImGui::GetContentRegionAvail().x - m_width_left;
        visual::Splitter("##XML_Splitter", true, 4.0f, &m_width_left, &left, 200.0f, 100.0f);

        ImGui::BeginChild("XML_LOADED", ImVec2(m_width_left,ImGui::GetContentRegionAvail().y-5),false,ImGuiWindowFlags_HorizontalScrollbar);
            drawAst(root_saved.get());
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

    void drawBind(const ast::AstElement* element)
    {
        if (!element)
            return;

        ImGui::SameLine();

        const void* bind = element->getBind();

        ImGui::TextColored(
            bindColor(bind),
            "[%p]",
            bind
            );
    }

    void drawAst(ast::AstElement* element) {
        if (!element) return;

        if (element->getStatus() == ast::AstElement::AST_RESTORED) {
            ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(0.5f,0.5f,0.5f,1.0f));
        } else if(element->getStatus() == ast::AstElement::AST_MERGED) {
            ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(0.5f,0.5f,0.0f,1.0f));
        } else if(element->getStatus() == ast::AstElement::AST_MODIFIED) {
            ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(0.0f,0.5f,5.0f,1.0f));
        } else {
            ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(1.0f,1.0f,1.0f,1.0f));
        }

        if (auto root = dynamic_cast<ast::AstRootElement*>(element)) {
            drawRoot(root);
        } else if (auto node = dynamic_cast<ast::AstNodeElement*>(element)) {
            long id = std::hash<std::string>{}(node->getClassName()) + (long) node->getBind();
            ImGui::PushID(id);
            drawNode(node);
            ImGui::PopID();
        } else if (auto node = dynamic_cast<ast::AstInternalDataElement*>(element)) {
            long id = std::hash<std::string>{}(node->getClassName()) + (long) node->getBind();
            ImGui::PushID(id);
            drawInternalData(node);
            ImGui::PopID();
        } else if (auto node = dynamic_cast<ast::AstInternalDataContainer*>(element)) {
            drawInternalDataContainer(node);
        } else if (auto node = dynamic_cast<ast::AstCommentElement*>(element)) {
            long id = std::hash<std::string>{}(node->getComment());
            ImGui::PushID(id);
            drawComment(node);
            ImGui::PopID();
        } else if (auto section = dynamic_cast<ast::AstSectionElement*>(element)) {
            long id = std::hash<std::string>{}(section->getSectionName()) + (long) section->getBind();
            ImGui::PushID(id);
            drawSection(section);
            ImGui::PopID();
        } else if (auto node = dynamic_cast<ast::AstNewLineElement*>(element)) {
            drawNewLine(node);
        } else if (auto attr= dynamic_cast<ast::AstAttribute*>(element)) {
            drawAttribute(attr);
        } else
            ImGui::Text("Unknown AST element : %s",element->getTypeInfo().name());

        ImGui::PopStyleColor();
    }


    void drawAttribute(ast::AstAttribute * attr) {
        if (ImGui::TreeNode(attr->getName().c_str()))
        {
            if (attr->hasValue()) {
                ImGui::BulletText("Value: %s", attr->getValue().c_str());
            }

            if (attr->isInProxyExport()) {
                ImGui::BulletText("Proxy In: %s", attr->getInProxyExport().c_str());
            }

            if (attr->isOutProxyExport()) {
                ImGui::BulletText("Proxy Out: %s", attr->getOutProxyExport().c_str());
            }

            if (attr->isInMultiplexExport()) {
                ImGui::BulletText("Mplex In %s", attr->getInMultiplexExport().c_str());
            }

            if (attr->isOutMultiplexExport()) {
                ImGui::BulletText("Mplex Out %s", attr->getOutMultiplexExport().c_str());
            }

            const auto& connections = attr->getConnectionPaths();
            if (!connections.empty())
            {
                if (ImGui::TreeNode("Connections"))
                {
                    for (const auto& c : connections)
                    {
                        if (c.node_attribute.empty()) ImGui::BulletText("%s",c.path_node.c_str());
                        else ImGui::BulletText("%s.%s",c.path_node.c_str(),c.node_attribute.c_str());
                    }
                    ImGui::TreePop();
                }
            }

            ImGui::TreePop();
        }
    }

    void drawNode(ast::AstNodeElement* node) {
        bool hasChildren =
            !node->getAttributes().empty() ||
            !node->getSections().empty();

        ImGuiTreeNodeFlags flags =
            hasChildren ? 0 :
            ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

        std::string name = node->getClassName();

        ImGui::SetNextItemOpen(true, ImGuiCond_Once);
        bool opened = ImGui::TreeNodeEx(node->getClassName().c_str(),flags);

        if (! node->getTemplateName().empty()) {
            ImGui::SameLine();
            ImGui::Text("t:%s ",node->getTemplateName().c_str());
        }

        if (! node->getNamespaceName().empty()) {
            ImGui::SameLine();
            ImGui::Text("n:%s ",node->getNamespaceName().c_str());
        }

        drawBind(node);

        if (!hasChildren)
            return;

        if (opened) {
            if (node->getAttributes().size()) {
                if (ImGui::TreeNode("Attributes")) {
                    for (const auto& [key, attr] : node->getAttributes()) {
                        bool hasDetails =
                            attr->hasValue() ||
                            attr->isInProxyExport() ||
                            attr->isOutProxyExport() ||
                            attr->isInMultiplexExport() ||
                            attr->isOutMultiplexExport() ||
                            !attr->getConnectionPaths().empty();

                        if (hasDetails) drawAst(attr.get());
                        else ImGui::BulletText("%s", key.c_str());
                    }

                    ImGui::TreePop();
                }
            }

            for (auto& child : node->getSections()) {
                drawAst(child.get());
            }

            ImGui::TreePop();
        }
    }

    void drawSection(ast::AstSectionElement * section) {
        bool hasChildren = !section->getChilds().empty();

        ImGuiTreeNodeFlags flags =
            hasChildren ? 0 :
                ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

        ImGui::SetNextItemOpen(true, ImGuiCond_Once);
        bool opened = ImGui::TreeNodeEx(section->getSectionName().c_str(), flags,"Section : [%s]",section->getSectionName().c_str());
        drawBind(section);

        if (opened) {
            for (auto& child : section->getChilds())
                drawAst(child.get());

            ImGui::TreePop();
        }
    }


    void drawInternalData(ast::AstInternalDataElement * node) {
        bool hasChildren = !node->getAttributes().empty() || !node->getChilds().empty();

        ImGuiTreeNodeFlags flags =
            hasChildren ? 0 :
            ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

        ImGui::SetNextItemOpen(true, ImGuiCond_Once);
        bool opened = ImGui::TreeNodeEx(node->getClassName().c_str(),flags);

        drawBind(node);

        if (!hasChildren)
            return;

        if (opened) {
            if (node->getAttributes().size()) {
                if (ImGui::TreeNode("Attributes")) {
                    for (const auto& [key, attr] : node->getAttributes()) {
                        bool hasDetails =
                            attr->hasValue() ||
                            attr->isInProxyExport() ||
                            attr->isOutProxyExport() ||
                            attr->isInMultiplexExport() ||
                            attr->isOutMultiplexExport() ||
                            !attr->getConnectionPaths().empty();

                        if (hasDetails) drawAst(attr.get());
                        else ImGui::BulletText("%s", key.c_str());
                    }

                    ImGui::TreePop();
                }
            }

            for (auto& child : node->getChilds())
                drawAst(child.get());

            ImGui::TreePop();
        }
    }

    void drawRoot(ast::AstRootElement* root) {
        bool hasChildren = !root->getSections().empty();

        ImGuiTreeNodeFlags flags =
            hasChildren ? 0 :
            ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

        if (!hasChildren)
            return;

        ImGui::SetNextItemOpen(true, ImGuiCond_Once);
        if (ImGui::TreeNodeEx("Root", flags)) {
            drawBind(root);

            for (auto& child : root->getSections())
                drawAst(child.get());

            ImGui::TreePop();
        }
    }

    void drawInternalDataContainer(ast::AstInternalDataContainer * element) {
        if (ImGui::TreeNode("InternalData")) {
            for (auto & child : element->getChilds())
            {
                drawAst(child.get());
            }

            ImGui::TreePop();
        }
    }

    void drawComment(ast::AstCommentElement * element) {
        if (ImGui::TreeNode("COMMENT")) {
            drawBind(element);
            ImGui::Text("%s",element->getComment().c_str());
            ImGui::TreePop();
        }
    }

    void drawNewLine(ast::AstNewLineElement * element) {
        ImGui::Text("\t\t\tNEW_LINE");
        drawBind(element);
    }


private:
    float m_width_left;
    unsigned m_selected_parser;
    ast::AstParserSPtr m_model_parser;
};

} // namespace assist::visual
