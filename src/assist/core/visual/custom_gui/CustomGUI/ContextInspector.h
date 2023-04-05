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

namespace assist::visual {

class ContextInspector : public BaseCustomGUI {
public:

    ContextInspector() {
    }

    void draw_node_menu(FlowView* fw, core::BaseNode * gui, bool isSelected) {
        ImGui::PushID(gui);

        if (ImGui::Selectable(gui->getName().c_str(), &isSelected))
        {
			if (ImGui::GetIO().KeyCtrl)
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
        ImGui::Separator();


		if(!atLeastOneSelected)
		{

			for(auto & obj : fw->getSelectedNodes())
				atLeastOneSelected |= obj.second;

		}

        if (atLeastOneSelected)
            showSelection(fw,paneWidth);

//        ImGui::EndChild();
    }

    void showSelection(FlowView * fw, float paneWidth) {
        ImGui::Separator();
        ImGui::GetWindowDrawList()->AddRectFilled(
            ImGui::GetCursorScreenPos(),
            ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
            ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);

        ImGui::Spacing(); ImGui::SameLine();
        ImGui::TextUnformatted("Selection");
		float max_x = ImGui::GetWindowPos().x + paneWidth - 20.0 ;


		for (auto it = fw->getSelectedNodes().begin(); it != fw->getSelectedNodes().end(); ++it)
		{
			if(it->second)
			{
				core::BaseNode *node = it->first;
				drawSelectedNode(node, paneWidth, max_x);
			}
		}


    }

    void drawSelectedNode(core::BaseNode * node, float /*paneWidth*/,float max_x) {
		if (ImGui::TreeNode(node->getName().c_str())) {
//            ImGui::Text(node->getNode()->getName().c_str());

			if (core::BaseDataContainer * dn = dynamic_cast<core::BaseDataContainer*>(node)) {
				if (ImGui::TreeNode("Value")) {

					auto data = dn->internalData().get<WidgetData>();
					if (data) data->draw(max_x-ImGui::GetCursorScreenPos().x,-1);
					else {
						auto new_data = WidgetFactory::getFactory()->create(dn);
						dn->internalData().set<WidgetData>(new_data);
						new_data->draw(max_x-ImGui::GetCursorScreenPos().x,-1);
					}

					ImGui::TreePop();
				}
//                    ImGui::Separator();
			}

			for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
				auto params = *it;

				if (ImGui::TreeNode(params->getName().c_str())) {
					auto data = params->internalData().get<WidgetData>();

					if (data == NULL) {
						auto new_data = WidgetFactory::getFactory()->create(params);
						params->internalData().set<WidgetData>(new_data);
						data = new_data;
					}

					data->draw(max_x-ImGui::GetCursorScreenPos().x,-1);

					ImGui::TreePop();
				}
			}

			if (ImGui::TreeNode("Parametric internal data"))
			{
				for (auto it = node->internalData().cbegin(); it != node->internalData().cend(); it++)
				{
					core::InternalDataContainer::InternalDataWithParams *IDWP;
                    if ((IDWP = dynamic_cast<core::InternalDataContainer::InternalDataWithParams *>(it->second.get())))
					{
						if (ImGui::TreeNode(it->second->getName().c_str()))
						{
							for (auto it = IDWP->getParams().cbegin();
								 it != IDWP->getParams().cend(); it++)
							{
								auto params = *it;

								if (ImGui::TreeNode(params->getName().c_str()))
								{
									auto data = params->internalData().get<WidgetData>();

									if (data == NULL)
									{
										auto new_data = WidgetFactory::getFactory()->create(params);
										params->internalData().set<WidgetData>(new_data);
										data = new_data;
									}

									data->draw(-1, -1);

									ImGui::TreePop();
								}
							}
							ImGui::TreePop();

						}

					}
				}
				ImGui::TreePop();
			}

			ImGui::TreePop();
		}
	}



private:

//	float m_w;
//	std::unordered_map<core::BaseNode *, bool> m_manuallySelectedNodes; //No need for shared pointed because if there is no nodeEditor, the item cannot be deleted;
};

}

