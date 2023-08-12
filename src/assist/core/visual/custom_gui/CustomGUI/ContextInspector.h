#pragma once

#include <memory>

#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <utility>

#include <assist/core/model/Base.h>
#include <assist/core/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/visual/custom_gui/CustomGUI/Utils.h>

#include <assist/core/visual/widget/WidgetFactory.h>
#include <assist/core/helper/BackTrace.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/model/ContextNode.h>

namespace assist::visual {

class ContextInspector : public BaseCustomGUI {
public:

    ContextInspector()
    : m_height(400)
    , m_bottom_height(0)
    , m_widget_node(core::BaseNode::WPtr())
    , m_widget_draw(NULL)
    {}

    void showSelection() {
		double paneWidth = ImGui::GetWindowSize().x;
		ImGui::GetWindowDrawList()->AddRectFilled(
				ImGui::GetCursorScreenPos(),
				ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
				ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);

		ImGui::Spacing(); ImGui::SameLine();
		ImGui::TextUnformatted("Selection");

//		for (auto it = fw->getSelectedNodes().begin(); it != fw->getSelectedNodes().end(); ++it) {
//			if(it->second) {
//				core::BaseNode *node = it->first;
//				drawSelectedNode(fw,node);
//			}
//		}
	}

    void showWidget() {
        auto node = m_widget_node.lock();
        if (!node) return;

        std::string name = node->getName() + "::" + m_widget_draw->getName();
		ImGui::Text("%s",name.c_str());

		m_widget_draw->draw(ImGui::GetWindowSize().x,m_bottom_height);
	}

    virtual void draw() override{
//        if(ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
//            m_widget_node = NULL;
//            m_widget_draw = NULL;
//        }

        if (m_widget_draw != NULL) {
            Splitter("##Selection_Context", false, 4.0f, &m_height, &m_bottom_height, 200.0f, 100.0f);
            m_bottom_height=ImGui::GetWindowSize().y - m_height - 45;
            ImGui::BeginChild("SelectionInsight", ImVec2(0, m_height),true);
                showContext(core::Context::getRootContext());
            ImGui::EndChild();

            ImGui::BeginChild("WidgetInsight", ImVec2(0, m_bottom_height),true);
                showWidget();
            ImGui::EndChild();

        } else {
            ImGui::BeginChild("SelectionInsight", ImVec2(0, 0),true);
                showContext(core::Context::getRootContext());
            ImGui::EndChild();
        }
    }


    void showContext(core::Context * ctx) {
//        ImGui::BeginChild("Selection", ImVec2(0, 0),true );
        double paneWidth = ImGui::GetWindowSize().x;
        ImGui::GetWindowDrawList()->AddRectFilled(
            ImGui::GetCursorScreenPos(),
            ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
            ImColor(ImGui::GetStyle().Colors[ImGuiCol_HeaderActive]), ImGui::GetTextLineHeight() * 0.25f);


        ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
                ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);

        ImGui::Text("Tasks");

		for (auto it = ctx->getTasks().cbegin(); it != ctx->getTasks().cend(); it++)
		{
            core::TaskNode::SPtr tn = (*it);
			if (ImGui::TreeNode(tn->getName().c_str()))
			{
                drawSelectedNode(tn,m_widget_node,m_widget_draw);
				ImGui::TreePop();
			}
		}


        ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
                ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);

        ImGui::Text("Data");

		for (auto it=ctx->getDatas().cbegin();it!=ctx->getDatas().cend();it++) {
            core::BaseDataNode::SPtr bn = (*it);
			if (ImGui::TreeNode(bn->getName().c_str()))
			{
                drawSelectedNode(bn, m_widget_node,m_widget_draw);
				ImGui::TreePop();
			}
		}


        ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
                ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);

        ImGui::Text("Context");

		for (auto it=ctx->getContexts().cbegin();it!=ctx->getContexts().cend();it++) {
            core::ContextNode::SPtr cn = (*it);
			if (ImGui::TreeNode(cn->getName().c_str()))
			{
				if (ImGui::TreeNode("params"))
				{
                    drawSelectedNode(cn,m_widget_node,m_widget_draw);
					ImGui::TreePop();
				}
				if (ImGui::TreeNode("nodes"))
				{
//					ImGui::BeginChild("ada", ImVec2(ImGui::GetContentRegionAvail().x,ImGui::GetContentRegionAvail().y/5.0),true);
                    showContext(cn.get());
//					ImGui::EndChild();
					ImGui::TreePop();
				}
				ImGui::TreePop();

			}
		}


    }

private:
    float m_height,m_bottom_height;
    core::BaseNode::WPtr m_widget_node;
    BaseWidgetSplitDrawer::SPtr m_widget_draw;
//	float m_w;
//	std::unordered_map<core::BaseNode *, bool> m_manuallySelectedNodes; //No need for shared pointed because if there is no nodeEditor, the item cannot be deleted;
};




}

