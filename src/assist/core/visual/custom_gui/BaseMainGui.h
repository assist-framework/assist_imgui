#pragma once

#include <assist/core/helper/NameDecoder.h>
#include <assist/core/visual/Utils.h>
#include <assist/core/visual/widget/WidgetData.h>
#include <assist/core/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/visual/custom_gui/CustomGuiContext.h>
#include <assist/core/visual/widget/WidgetFactory.h>


namespace assist::visual
{
using namespace visual;


class BaseMainGUI : public core::InternalDataContainer::InternalDataWithParams
{
	public:
	core::Params<std::vector < std::string>> d_drawnItems;
//	core::Params<std::string> d_selected;
	typedef std::shared_ptr<BaseMainGUI> SPtr;


	BaseMainGUI()
	: d_drawnItems(initParams(&d_drawnItems, "drawnItems", "List of current item to draw"))
//	, d_selected(initParams(&d_selected, "selected", "The selected tab"))
//	, m_firstDraw(true)
	{ }

	virtual ~BaseMainGUI() = default;

	virtual bool draw(FlowView * fw) = 0;

	virtual void init()
	{
		for(std::string item : d_drawnItems.getValue())
		{
			BaseCustomGUI* gui = core::utils::getObjectFromName(item,CustomGuiContext::getGUIContext()->getGuiItems());
			if(gui)
				drawGUI(gui);
		}
	}

	void drawInternal(FlowView * fw)
	{
//		if(m_firstDraw)
//		{
//			firstDraw(fw);
//			return;
//		}

		ImGui::BeginTabBar("MainTabBar",ImGuiTabBarFlags_Reorderable);

		auto & main_gui_items = getDrawnObjects();

		std::list<BaseCustomGUI* > objectToDelete;



		for (auto it = main_gui_items.begin(); it != main_gui_items.end(); ++it)
		{
			if (it->second)
			{
				if (ImGui::BeginTabItem((it->first->getName()).c_str(), &(it->second)))
				{
					it->first->draw(fw);
					ImGui::EndTabItem();
//					d_selected.setValue(it->first->getName());
				}
			}
			else
				objectToDelete.push_back(it->first);
		}


		ImGui::EndTabBar();



		for (auto it = objectToDelete.begin(); it != objectToDelete.end(); ++it )
		{
			delDrawnGUI(*it);
		}
//		m_firstDraw = false;

	}
//
//	void firstDraw(FlowView * fw)
//	{
//		ImGui::BeginTabBar("MainTabBar",ImGuiTabBarFlags_Reorderable | ImGuiTabBarFlags_AutoSelectNewTabs);
//
//		auto & main_gui_items = getDrawnObjects();
//
//
//		for (auto it = main_gui_items.begin(); it != main_gui_items.end(); ++it)
//		{
//			if (it->second && it->first->getName()!=d_selected.getValue())
//			{
//				if (ImGui::BeginTabItem((it->first->getName()).c_str(), &(it->second)))
//				{
//					it->first->draw(fw);
//					ImGui::EndTabItem();
//				}
//			}
//		}
//		for (auto it = main_gui_items.begin(); it != main_gui_items.end(); ++it )
//		{
//			if (it->second && it->first->getName()==d_selected.getValue())
//			{
//				if (ImGui::BeginTabItem((it->first->getName()).c_str(), &(it->second)),ImGuiTabItemFlags_SetSelected | ImGuiTabItemFlags_Leading)
//				{
//					it->first->draw(fw);
//					ImGui::EndTabItem();
//				}
//			}
//		}
//		ImGui::EndTabBar();
//
//		m_firstDraw = false;
//	}

	void drawGUI(BaseCustomGUI *item)
	{
		auto it = m_drawnObject.find(item);
		if (it == m_drawnObject.cend()) m_drawnObject.insert(std::make_pair(item, true)); //No else cause if it exists the pointers are equal
		if (std::find(d_drawnItems.getValue().cbegin(), d_drawnItems.getValue().cend(), item->getName()) == d_drawnItems.getValue().cend())
		{
			d_drawnItems.beginEdit().push_back(item->getName());
		}
		item->d_name.addCallback([this](){this->nameChanged();});
		d_drawnItems.endEdit();
	}

	void nameChanged()
	{
		d_drawnItems.beginEdit().resize(m_drawnObject.size());
		for(auto drawObj : m_drawnObject)
			d_drawnItems.beginEdit().push_back(drawObj.first->getName());
		d_drawnItems.endEdit();
	}

	void delDrawnGUI(BaseCustomGUI *item)
	{
		auto itt = m_drawnObject.find(item);
		if (itt != m_drawnObject.cend()) m_drawnObject.erase(itt);
		else return;

//		if(itt->first->getName() == d_selected.getValue())
//			d_selected.setValue("");

		auto &dataDrawn = d_drawnItems.beginEdit();
		//If not returned then the object is in the potential list
		std::vector<std::string>::const_iterator it_data = std::find(dataDrawn.cbegin(), dataDrawn.cend(),
																	 item->getName());
		if (it_data != d_drawnItems.getValue().end())
		{
			dataDrawn.erase(it_data);
		}

	}


	std::unordered_map<BaseCustomGUI *, bool> & getDrawnObjects()
	{
		return m_drawnObject;
	}

private:
	std::unordered_map<BaseCustomGUI *, bool> m_drawnObject;
//	bool m_firstDraw;

};

}