#pragma once
#include <assist/core/model/Base.h>
#include <assist/core/visual/FlowView.h>

namespace assist::visual
{

	static inline void parametrize(core::ParametricObject* po)
	{
        core::BaseDataContainer* dataNode;
        if(dataNode = dynamic_cast<core::BaseDataContainer*>(po))
        {
            if (ImGui::TreeNode("Value")) {

                auto data = dataNode->internalData().get<WidgetData>();
                if (data) data->draw(ImGui::GetWindowContentRegionWidth(),-1);
                else {
                    auto new_data = WidgetFactory::getFactory()->create(dataNode);
                    dataNode->internalData().set<WidgetData>(new_data);
                    new_data->draw(ImGui::GetWindowContentRegionWidth(),-1);
                }

                ImGui::TreePop();
            }
        }
		for (auto it = po->getParams().cbegin(); it != po->getParams().cend(); it++)
		{
			auto params = *it;

			if (ImGui::TreeNode(params->getName().c_str()))
			{
				auto data = params->internalData().get<visual::WidgetData>();

				if (data == NULL)
				{
					auto new_data = WidgetFactory::getFactory()->create(params);
					params->internalData().set<WidgetData>(new_data);
					data = new_data;
				}

				data->draw(ImGui::GetWindowContentRegionWidth(), -1);

				ImGui::TreePop();
			}
		}
		if(po->getParams().empty())
			ImGui::TextWrapped("No parameter available");

	}
}