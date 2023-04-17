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

    ContextInspector() {
    }

    void draw_node_menu(FlowView* fw, core::BaseNode * gui, bool isSelected) {
        ImGui::PushID(gui);

        if (ImGui::Selectable(gui->getName().c_str(), &isSelected,ImGuiSelectableFlags_AllowDoubleClick))
        {
			if(ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
			{
				fw->addPopUp(std::bind([gui](){
					if(core::Context::getRootContext()->isObjectInContext(gui))
					{
						visual::parametrize(gui);
						return true;
					}
					else
						return false;}),gui->getName() + std::string(" parametrization"));
				for(auto & it : fw->getSelectedNodes())
				{
					it.second = false;
				}
				fw->getSelectedNodes()[gui] = true;
			}
			else if (ImGui::GetIO().KeyCtrl)
			{
				if (isSelected)
                    fw->getSelectedNodes()[gui] = true;
				else
                    fw->getSelectedNodes()[gui] = false;
			}
			else
			{
				bool oldValue = fw->getSelectedNodes()[gui];
				for(auto & it : fw->getSelectedNodes())
				{
					it.second = false;
				}
                fw->getSelectedNodes()[gui] = !oldValue;
			}
        }


        ImGui::PopID();
    }


    virtual void draw(FlowView * fw) override{


//        ImGui::BeginChild("Selection", ImVec2(0, 0),true );
		double paneWidth = ImGui::GetWindowSize().x;
        ImGui::GetWindowDrawList()->AddRectFilled(
            ImGui::GetCursorScreenPos(),
            ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
            ImColor(ImGui::GetStyle().Colors[ImGuiCol_HeaderActive]), ImGui::GetTextLineHeight() * 0.25f);


		bool atLeastOneSelected = false;
//		ImGui::SameLine();
//		std::cout<<(ed::GetNodeCount() ? "Node editor has been loaded" : "Node editor has not been loaded" )<<std::endl;

		if(ImGui::TreeNodeEx("Tasks",ImGuiTreeNodeFlags_SpanAvailWidth ))
		{

			for (auto it = fw->getContext()->getTasks().cbegin(); it != fw->getContext()->getTasks().cend(); it++)
			{
				core::TaskNode * tn = *it;
				;

				bool isSelected = false;

				auto it2 = fw->getSelectedNodes().find(tn);
				if(it2!=fw->getSelectedNodes().end())
					isSelected = it2->second ;

				atLeastOneSelected |= isSelected;

				draw_node_menu(fw,tn, isSelected);
			}
			ImGui::TreePop();
		}

        ImGui::GetWindowDrawList()->AddRectFilled(
            ImGui::GetCursorScreenPos(),
            ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
            ImColor(ImGui::GetStyle().Colors[ImGuiCol_HeaderActive]), ImGui::GetTextLineHeight() * 0.25f);

		if(ImGui::TreeNodeEx("Data",ImGuiTreeNodeFlags_SpanAvailWidth ))
		{
			for (auto it=fw->getContext()->getData().cbegin();it!=fw->getContext()->getData().cend();it++) {
				core::BaseDataNode* bn = (*it);

				bool isSelected = false;

				auto it2 = fw->getSelectedNodes().find(bn);
				if(it2!=fw->getSelectedNodes().end())
					isSelected = it2->second ;

				atLeastOneSelected |= isSelected;

				draw_node_menu(fw,bn,isSelected);
			}

			ImGui::TreePop();
		}
//        ImGui::Separator();


		if(!atLeastOneSelected)
		{

			for(auto & obj : fw->getSelectedNodes())
				atLeastOneSelected |= obj.second;

		}

//        if (atLeastOneSelected)
//            showSelection(fw,paneWidth);

//        ImGui::EndChild();
    }





private:

//	float m_w;
//	std::unordered_map<core::BaseNode *, bool> m_manuallySelectedNodes; //No need for shared pointed because if there is no nodeEditor, the item cannot be deleted;
};

}

