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

namespace assist::visual
{

class SelectionInsight: public BaseCustomGUI
{
public:

	SelectionInsight()
	{
	}

	virtual void draw(FlowView * fw) override
	{
		double paneWidth = ImGui::GetWindowSize().x;

		showSelection(fw,paneWidth);
	}

	void showSelection(FlowView * fw, float paneWidth) {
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

            if(node->internalData().size())
            {
                if (ImGui::TreeNode("Internal data"))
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
                        else
                        {
                            ImGui::MenuItem(it->second.get()->getName().c_str());
                        }
                    }
                    ImGui::TreePop();

                }
            }
			ImGui::TreePop();
		}
	}
};

}
