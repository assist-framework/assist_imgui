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
#include <assist/core/visual/custom_gui/CustomGUI/Utils.h>

#include <assist/core/visual/widget/WidgetFactory.h>
#include <assist/core/helper/BackTrace.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>

namespace assist::visual {

class ContextInspector : public BaseCustomGUI {
public:

    ContextInspector()
    : m_height(400)
    , m_bottom_height(0)
    , m_widget_node(NULL)
    , m_widget_draw(NULL)
    {}

    void showWidget(FlowView * /*fw*/) {
        if (m_widget_node==NULL) return;

        std::string name = m_widget_node->getName() + "::" + m_widget_draw->getName();
        ImGui::Text("%s",name.c_str());

        m_widget_draw->draw(ImGui::GetWindowSize().x,m_bottom_height);
    }

    bool MenuSelect(const char* name, void * data) {
        bool selected = m_widget_draw!=NULL && m_widget_draw->getVoid() == data;
        return ImGui::Selectable(name, &selected);
    }

    void draw_node_menu(FlowView* fw, core::BaseNode * node) {
        ImGui::PushID(node);

        if (fw->getSelectedNodes()[node]) {
            ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(ImGui::GetWindowSize().x, ImGui::GetTextLineHeight()),
                ImColor(ImGui::GetStyle().Colors[ImGuiCol_HeaderActive]), ImGui::GetTextLineHeight() * 0.25f);

        }

//        ImGuiTreeNodeFlags flags=0;
//        if (isSelected) flags |= ImGuiTreeNodeFlags_Selected;
//        if(ImGui::TreeNodeEx(node->getName().c_str(),flags )) {
//            fw->getSelectedNodes()[node] = true;



        if (ImGui::TreeNode(node->getName().c_str())) {


            if (core::BaseDataContainer * dn = dynamic_cast<core::BaseDataContainer*>(node)) {
                if (MenuSelect("Value",dn)) {
                    m_widget_node = node;
                    m_widget_draw = BaseWidgetSplitDrawer::SPtr(new WidgetSplitValueDrawer(dn));
                }
            }

            for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
                auto params = *it;

                if (MenuSelect(params->getName().c_str(),params)) {
                    m_widget_node = node;
                    m_widget_draw = BaseWidgetSplitDrawer::SPtr(new WidgetSplitParamsDrawer(params));
                }
            }

            if (core::TaskNode * tn = dynamic_cast<core::TaskNode*>(node)) {
                const std::set<core::BaseDataLinkContainer*> & outData = tn->getOutputData();

                for (auto it=outData.cbegin();it!=outData.cend();it++) {
                    core::BaseDataLinkContainer* dataOut = *it;
                    if (MenuSelect(dataOut->getName().c_str(),dataOut)) {
                        m_widget_node = node;
                        m_widget_draw = BaseWidgetSplitDrawer::SPtr(new WidgetSplitDaraOutDrawer(dataOut));
                    }
                }
            }

//			else if (ImGui::GetIO().KeyCtrl)
//			{
//				if (isSelected)
//                    fw->getSelectedNodes()[gui] = true;
//				else
//                    fw->getSelectedNodes()[gui] = false;
//			}
//			else
//			{
//				bool oldValue = fw->getSelectedNodes()[gui];
//				for(auto & it : fw->getSelectedNodes())
//				{
//					it.second = false;
//				}
//                fw->getSelectedNodes()[gui] = !oldValue;
//			}

            bool isSelected = false;
            if (ImGui::Selectable("open...", &isSelected,ImGuiSelectableFlags_AllowDoubleClick)) {
                if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                    fw->addPopUp(std::bind([node](){
                        if(core::Context::getRootContext()->isObjectInGlobalContext(node))
                        {
                            visual::parametrize(node);
                            return true;
                        }
                        else
                            return false;
                    }),node->getName() + std::string(" parametrization"));

                    for(auto & it : fw->getSelectedNodes())
                    {
                        it.second = false;
                    }

                    fw->getSelectedNodes()[node] = true;
                }
            }

            ImGui::TreePop();
        } else {
            if (m_widget_node==node) {
                m_widget_draw = NULL;
                m_widget_node = NULL;
            }
        }

        ImGui::PopID();
    }


    virtual void draw(FlowView * fw) override{
//        if(ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
//            m_widget_node = NULL;
//            m_widget_draw = NULL;
//        }

        if (m_widget_draw != NULL) {
            Splitter("##Selection_Context", false, 4.0f, &m_height, &m_bottom_height, 200.0f, 100.0f);
            m_bottom_height=ImGui::GetWindowSize().y - m_height - 45;
            ImGui::BeginChild("SelectionInsight", ImVec2(0, m_height),true);
                showContext(fw);
            ImGui::EndChild();

            ImGui::BeginChild("WidgetInsight", ImVec2(0, m_bottom_height),true);
                showWidget(fw);
            ImGui::EndChild();

        } else {
            ImGui::BeginChild("SelectionInsight", ImVec2(0, 0),true);
                showContext(fw);
            ImGui::EndChild();
        }
    }


    void showContext(FlowView * fw) {
//        ImGui::BeginChild("Selection", ImVec2(0, 0),true );
        double paneWidth = ImGui::GetWindowSize().x;
        ImGui::GetWindowDrawList()->AddRectFilled(
            ImGui::GetCursorScreenPos(),
            ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
            ImColor(ImGui::GetStyle().Colors[ImGuiCol_HeaderActive]), ImGui::GetTextLineHeight() * 0.25f);


//		bool atLeastOneSelected = false;
//		ImGui::SameLine();
//		std::cout<<(ed::GetNodeCount() ? "Node editor has been loaded" : "Node editor has not been loaded" )<<std::endl;

//        ImGui::GetWindowDrawList()->AddRectFilled(
//            ImGui::GetCursorScreenPos(),
//            ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
//            ImColor(ImGui::GetStyle().Colors[ImGuiCol_HeaderActive]), ImGui::GetTextLineHeight() * 0.25f);

        ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
                ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);

        ImGui::Text("Tasks");

//        if(ImGui::TreeNodeEx("Tasks",ImGuiTreeNodeFlags_SpanAvailWidth ))
//        {

            for (auto it = fw->getContext()->getTasks().cbegin(); it != fw->getContext()->getTasks().cend(); it++)
            {
                core::TaskNode * tn = *it;

//                bool isSelected = false;

//                auto it2 = fw->getSelectedNodes().find(tn);
//                if(it2!=fw->getSelectedNodes().end())
//                    isSelected = it2->second ;

//				atLeastOneSelected |= isSelected;

                draw_node_menu(fw,tn);
            }
//            ImGui::TreePop();
//        }

        ImGui::Separator();

        ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
                ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);

        ImGui::Text("Data");

//        ImGui::Separator();


//        if(ImGui::TreeNodeEx("Data",ImGuiTreeNodeFlags_SpanAvailWidth ))
//        {
            for (auto it=fw->getContext()->getDatas().cbegin();it!=fw->getContext()->getDatas().cend();it++) {
                core::BaseDataNode* bn = (*it);

//                bool isSelected = false;

//                auto it2 = fw->getSelectedNodes().find(bn);
//                if(it2!=fw->getSelectedNodes().end())
//                    isSelected = it2->second ;

//				atLeastOneSelected |= isSelected;

                draw_node_menu(fw,bn);
            }

//            ImGui::TreePop();
//        }
    }

private:
    float m_height,m_bottom_height;
    core::BaseNode * m_widget_node;
    BaseWidgetSplitDrawer::SPtr m_widget_draw;
//	float m_w;
//	std::unordered_map<core::BaseNode *, bool> m_manuallySelectedNodes; //No need for shared pointed because if there is no nodeEditor, the item cannot be deleted;
};

}

