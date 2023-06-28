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

class ContextInspector : public BaseCustomGUI, public WidgetSplitterContainer {
public:

    ContextInspector()
    : m_height(400)
    , m_bottom_height(0)
    , m_widget_node(NULL)
    , m_widget_draw(NULL)
    {}

    void deselectWidget() override {
        m_widget_node = NULL;
        m_widget_draw = NULL;
    }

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

    void drawSelectedNode(core::BaseNode * node) {

            if (core::BaseDataContainer * dn = dynamic_cast<core::BaseDataContainer*>(node)) {
                if (MenuSelect("Value",dn)) {
                    m_widget_node = node;
                    auto widget_draw = BaseWidgetSplitDrawer::SPtr(new WidgetSplitValueDrawer(this,dn));
                    m_widget_draw = widget_draw;

                    if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                    {
                        node->internalData().get_or_create<TemporaryPopUpContainer>()->addPopup([widget_draw]()
                                                                                                {
                                                                                                    ImVec2 size = ImGui::GetContentRegionAvail();
                                                                                                    widget_draw->draw(size.x,size.y);
                                                                                                    return true;

                                                                                                },("Data node " + dn->getName() + " value" ).c_str());
                    }
                }
            }

            for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
                auto params = *it;

                if (MenuSelect(params->getName().c_str(),params)) {
                    m_widget_node = node;
                    auto widget_draw = BaseWidgetSplitDrawer::SPtr(new WidgetSplitParamsDrawer(this,params));
                    m_widget_draw = widget_draw;

                    if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                    {
                        node->internalData().get_or_create<TemporaryPopUpContainer>()->addPopup([widget_draw]()
                                                                                                {
                                                                                                    ImVec2 size = ImGui::GetContentRegionAvail();
                                                                                                    widget_draw->draw(size.x,size.y);
                                                                                                    return true;

                                                                                                },(node->getName() + " param : " + params->getName()).c_str());
                    }
                }
            }

            if (core::TaskNode * tn = dynamic_cast<core::TaskNode*>(node))
            {
                const std::set<core::BaseDataLinkContainer*> & outData = tn->getOutputData();
                if(outData.size())
                {
                    for (core::BaseDataLinkContainer* dataOut : outData)
                    {
                        if (MenuSelect(dataOut->getName().c_str(),dataOut))
                        {
                            m_widget_node = node;
                            auto widget_draw = BaseWidgetSplitDrawer::SPtr(new WidgetSplitDataOutDrawer(this,dataOut));
                            m_widget_draw = widget_draw;

                            std::cout<<"Drawing dataout : "<<dataOut->getName()<<std::endl;

                            if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                            {
                                std::cout<<"Dataout is double clicked !"<<std::endl;

                                tn->internalData().get_or_create<TemporaryPopUpContainer>()->addPopup([widget_draw]()
                                                                                                      {
                                                                                                          ImVec2 size = ImGui::GetContentRegionAvail();
                                                                                                          widget_draw->draw(size.x,size.y);
                                                                                                          return true;

                                                                                                      },(tn->getName() + " data out : " + dataOut->getName()).c_str());
                            }
                        }
                    }
                }

                if (MenuSelect("Internal Task", tn))
                {
                    m_widget_node = node;
                    auto widget_draw = BaseWidgetSplitDrawer::SPtr(new WidgetSplitInternalTasks(tn));
                    m_widget_draw = widget_draw;
                    if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                    {
                        tn->internalData().get_or_create<TemporaryPopUpContainer>()->addPopup([widget_draw]()
                                                                                              {
                                                                                                  ImVec2 size = ImGui::GetContentRegionAvail();
                                                                                                  widget_draw->draw(size.x,size.y);
                                                                                                  return true;

                                                                                              },(tn->getName() + " internal tasks").c_str());
                    }

                }

                if (MenuSelect("Infos", &(tn->getInternalStream())))
                {
                    m_widget_node = node;
                    auto widget_draw =BaseWidgetSplitDrawer::SPtr(new WidgetSplitInfos(&(tn->getInternalStream())));
                    m_widget_draw = widget_draw;

                    if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                    {
                        tn->internalData().get_or_create<TemporaryPopUpContainer>()->addPopup([widget_draw]()
                                                                                              {
                                                                                                  ImVec2 size = ImGui::GetContentRegionAvail();
                                                                                                  widget_draw->draw(size.x,size.y);
                                                                                                  return true;

                                                                                              },(tn->getName() + " infos").c_str());
                    }
                }
            }

    }

    void showWidget() {
		if (m_widget_node==NULL) return;

		std::string name = m_widget_node->getName() + "::" + m_widget_draw->getName();
		ImGui::Text("%s",name.c_str());

		m_widget_draw->draw(ImGui::GetWindowSize().x,m_bottom_height);
	}


	bool MenuSelect(const char* name, const void * data) {
		return ImGui::Selectable(name, (m_widget_draw!=NULL && m_widget_draw->getVoid() == data),ImGuiSelectableFlags_AllowDoubleClick);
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
			core::TaskNode * tn = *it;
			if (ImGui::TreeNode(tn->getName().c_str()))
			{
                drawSelectedNode(tn);
				ImGui::TreePop();
			}
		}


        ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
                ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);

        ImGui::Text("Data");

		for (auto it=ctx->getDatas().cbegin();it!=ctx->getDatas().cend();it++) {
			core::BaseDataNode* bn = (*it);
			if (ImGui::TreeNode(bn->getName().c_str()))
			{
                drawSelectedNode(bn);
				ImGui::TreePop();
			}
		}


        ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
                ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);

        ImGui::Text("Context");

		for (auto it=ctx->getContexts().cbegin();it!=ctx->getContexts().cend();it++) {
			core::ContextNode* cn = (*it);
			if (ImGui::TreeNode(cn->getName().c_str()))
			{
				if (ImGui::TreeNode("params"))
				{
                    drawSelectedNode(cn);
					ImGui::TreePop();
				}
				if (ImGui::TreeNode("nodes"))
				{
//					ImGui::BeginChild("ada", ImVec2(ImGui::GetContentRegionAvail().x,ImGui::GetContentRegionAvail().y/5.0),true);
                    showContext(cn);
//					ImGui::EndChild();
					ImGui::TreePop();
				}
				ImGui::TreePop();

			}
		}


    }

private:
    float m_height,m_bottom_height;
    core::BaseNode * m_widget_node;
    BaseWidgetSplitDrawer::SPtr m_widget_draw;
//	float m_w;
//	std::unordered_map<core::BaseNode *, bool> m_manuallySelectedNodes; //No need for shared pointed because if there is no nodeEditor, the item cannot be deleted;
};




}

