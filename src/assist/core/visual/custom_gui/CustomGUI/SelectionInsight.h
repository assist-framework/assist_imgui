#pragma once
#include <memory>

#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <utility>

#include <assist/core/model/Base.h>

#include <assist/core/visual/FlowView.h>
#include <assist/core/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/visual/widget/WidgetFactory.h>
#include <assist/core/helper/BackTrace.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/visual/custom_gui/CustomGUI/Utils.h>

namespace assist::visual {

class SelectionInsight: public BaseCustomGUI {
public:

	SelectionInsight()
    : m_height(400)
    , m_bottom_height(0)
    , m_widget_node(NULL)
    , m_widget_draw(NULL)
    , m_selected(false)
	{}

    void draw(FlowView * fw) override {
        auto it_widget=fw->getSelectedNodes().find(m_widget_node);
        if (it_widget==fw->getSelectedNodes().cend()) {
            m_widget_node = NULL;
            m_widget_draw = NULL;
        } else if (it_widget->second == false) {
            m_widget_node = NULL;
            m_widget_draw = NULL;
        }

//		double paneWidth = ImGui::GetWindowSize().x;

        if (m_widget_node) {
            Splitter("##Selection_Splitter", false, 4.0f, &m_height, &m_bottom_height, 200.0f, 100.0f);
            m_bottom_height=ImGui::GetWindowSize().y - m_height - 70;
            ImGui::BeginChild("SelectionInsight", ImVec2(0, m_height),true);
                showSelection(fw);
            ImGui::EndChild();

            ImGui::BeginChild("WidgetInsight", ImVec2(0, m_bottom_height),true);
                showWidget(fw);
            ImGui::EndChild();

        } else {
            ImGui::BeginChild("SelectionInsight", ImVec2(0, 0),true);
                showSelection(fw);
            ImGui::EndChild();
        }
	}

    void showSelection(FlowView * fw) {
        double paneWidth = ImGui::GetWindowSize().x;
		ImGui::GetWindowDrawList()->AddRectFilled(
				ImGui::GetCursorScreenPos(),
				ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
				ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);

		ImGui::Spacing(); ImGui::SameLine();
		ImGui::TextUnformatted("Selection");

        for (auto it = fw->getSelectedNodes().begin(); it != fw->getSelectedNodes().end(); ++it) {
            if(it->second) {
				core::BaseNode *node = it->first;
                drawSelectedNode(fw,node);
			}
        }
	}

    bool MenuSelect(const char* name, void * data) {

        if (m_widget_draw!=NULL && m_widget_draw->getVoid() == data) {
            return ImGui::Selectable(name, &m_selected);
        } else {
            return ImGui::MenuItem(name);
        }
    }

    void drawSelectedNode(FlowView * fw,core::BaseNode * node) {
		if (ImGui::TreeNode(node->getName().c_str())) {
            if (core::BaseDataContainer * dn = dynamic_cast<core::BaseDataContainer*>(node)) {
                if (MenuSelect("Value",dn)) {
                    m_widget_node = node;
                    m_widget_draw = BaseWidgetSplitDrawer::SPtr(new WidgetSplitValueDrawer(dn));
                    m_selected = true;
                }
            }

            for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
                auto params = *it;

                if (MenuSelect(params->getName().c_str(),params)) {
                    m_widget_node = node;
                    m_widget_draw = BaseWidgetSplitDrawer::SPtr(new WidgetSplitParamsDrawer(params));
                    m_selected = true;
                }
            }

            if (core::TaskNode * tn = dynamic_cast<core::TaskNode*>(node)) {
				auto outData = tn->getOutputData();
                if(outData.size()) {
                    for (auto dataOut: outData) {
                        if (MenuSelect(dataOut->getName().c_str(),dataOut)) {
                            m_widget_node = node;
                            m_widget_draw = BaseWidgetSplitDrawer::SPtr(new WidgetSplitDaraOutDrawer(dataOut));
                            m_selected = true;
                        }
                    }
				}

				if (ImGui::Selectable("Internal Task", &m_selected))
				{
					m_widget_node = node;
					m_widget_draw = BaseWidgetSplitDrawer::SPtr(new WidgetSplitInternalTasks(tn));
					m_selected = true;
				}

				if (ImGui::Selectable("Infos", &m_selected))
				{
					m_widget_node = node;
					m_widget_draw = BaseWidgetSplitDrawer::SPtr(new WidgetSplitInfos(tn));
					m_selected = true;
				}
			}

            bool isSelected=false;
            if (ImGui::Selectable("open...", &isSelected,ImGuiSelectableFlags_AllowDoubleClick)) {
                if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
					if (core::TaskNode * tn = dynamic_cast<core::TaskNode*>(node))
					{
						auto widget_drawInternal = BaseWidgetSplitDrawer::SPtr(new WidgetSplitInternalTasks(tn));
						auto widget_drawInfo = BaseWidgetSplitDrawer::SPtr(new WidgetSplitInfos(tn));

						tn->internalData().get_or_create<TemporaryPopUpContainer>()->addPopup(std::bind([node,widget_drawInternal,widget_drawInfo](){
							if(core::Context::getRootContext()->isObjectInContext(node))
							{
								ImGui::BeginTabBar(node->getName().c_str());
								if (ImGui::BeginTabItem("Prametrize"))
								{
									visual::parametrize(node);
									ImGui::EndTabItem();
								}
								if (ImGui::BeginTabItem("InternalTasks"))
								{
									widget_drawInternal->draw(ImGui::GetContentRegionAvail().x,ImGui::GetContentRegionAvail().y);
									ImGui::EndTabItem();
								}
								if (ImGui::BeginTabItem("Infos"))
								{
									widget_drawInfo->draw(ImGui::GetContentRegionAvail().x,ImGui::GetContentRegionAvail().y);
									ImGui::EndTabItem();
								}
								ImGui::EndTabBar();
								return true;
							}
							else
								return false;
						}),node->getName() + std::string(" parametrization"));
					}
					else
					{
						node->internalData().get_or_create<TemporaryPopUpContainer>()->addPopup(std::bind([node](){
							if(core::Context::getRootContext()->isObjectInContext(node))
							{
								visual::parametrize(node);
								return true;
							}
							else
								return false;
						}),node->getName() + std::string(" parametrization"));
					}


                    for(auto & it : fw->getSelectedNodes())
                    {
                        it.second = false;
                    }

                    fw->getSelectedNodes()[node] = true;
                }
            }

			ImGui::TreePop();
		}
	}

    void showWidget(FlowView * /*fw*/) {
        if (m_widget_node==NULL) return;

        std::string name = m_widget_node->getName() + "::" + m_widget_draw->getName();
        ImGui::Text("%s",name.c_str());

        m_widget_draw->draw(ImGui::GetWindowSize().x,m_bottom_height);
    }

private:
    float m_height,m_bottom_height;
    core::BaseNode * m_widget_node;
    BaseWidgetSplitDrawer::SPtr m_widget_draw;
    bool m_selected;

};

}
