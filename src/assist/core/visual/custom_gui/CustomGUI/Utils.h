#pragma once
#include <assist/core/model/Base.h>
#include <assist/core/visual/FlowView.h>

namespace assist::visual
{

	static inline void parametrize(core::ParametricObject* po)
	{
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