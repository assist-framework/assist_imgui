#pragma once
#include <assist/core/model/Base.h>
#include <assist/core/visual/FlowView.h>

namespace assist::visual
{

	static inline void parametrize(core::ParametricObject* po)
	{
        core::BaseDataContainer* dataNode;
        if ((dataNode = dynamic_cast<core::BaseDataContainer*>(po))) {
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


    static inline bool draw_selection_tree(const char * name, core::NamespaceMapEntries::SPtr map,core::BaseObjectDescription & arg) {
        if (ImGui::TreeNodeEx(name)) {
            for (unsigned i=0;i<map->m_class_template.size();i++) {
                std::string name = map->m_class_template[i].first;
                if (map->m_class_template[i].second.size())
                    name += std::string("<") + map->m_class_template[i].second + std::string(">");

                if (ImGui::MenuItem(name.c_str())) {
                    arg.className = map->m_class_template[i].first;
                    arg.templateName = map->m_class_template[i].second;

                    ImGui::TreePop();
                    return true;
                }
            }


            for (auto it=map->m_childs.begin();it!=map->m_childs.end();it++) {
                bool res = draw_selection_tree(it->first.c_str(),it->second,arg);
                if (res) {
                    ImGui::TreePop();
                    return true;
                }
            }

            ImGui::TreePop();
        }

        return false;
    }

    static inline bool draw_menu_tree(const char * name, core::NamespaceMapEntries::SPtr map,core::BaseObjectDescription & arg,const std::string & filter = std::string()) {
        if (ImGui::BeginMenu(name)) {
            for (unsigned i=0;i<map->m_class_template.size();i++) {
                std::string name = map->m_class_template[i].first;
                if (map->m_class_template[i].second.size())
                    name += std::string("<") + map->m_class_template[i].second + std::string(">");

                if (ImGui::MenuItem(name.c_str())) {
                    arg.className = map->m_class_template[i].first;
                    arg.templateName = map->m_class_template[i].second;

                    ImGui::EndMenu();
                    return true;
                }
            }

            for (auto it=map->m_childs.begin();it!=map->m_childs.end();it++) {
                bool res = draw_menu_tree(it->first.c_str(),it->second,arg,filter);
                if (res) {
                    ImGui::EndMenu();
                    return true;
                }
            }

            ImGui::EndMenu();
        }

        return false;
    }
}
