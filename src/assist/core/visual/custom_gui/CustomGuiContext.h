#pragma once

#include <assist/core/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/model/Base.h>
#include <assist/core/helper/XmlLoader.h>
#include <assist/core/Utils.h>



namespace assist::visual
{

class CustomGuiContext
{
	friend core::InternalDataContainer;

public:

	~CustomGuiContext() = default;



	inline bool setGUI(BaseCustomGUI * ptr)
	{
		if(assist::core::utils::getObjectFromName(ptr->getName(),m_guiItems)) return false;
		return m_guiItems.insert(ptr).second;
	}


	inline BaseCustomGUI* getGui(std::string guiName)
	{
		return assist::core::utils::getObjectFromName(guiName,m_guiItems);
	}


	std::set<BaseCustomGUI* >& getGuiItems()
	{
		return m_guiItems;
	}

	virtual core::InternalDataContainer & internalData() { return m_internalDatas; };

	static CustomGuiContext* getGUIContext();

private:

	CustomGuiContext() = default;


	void delGUI(BaseCustomGUI* gui)
	{
		auto it = m_guiItems.find(gui);
		if( it != m_guiItems.end())
		{
			m_guiItems.erase(it);
			delete gui;
		}
	}

	std::set<BaseCustomGUI* > m_guiItems;
	core::InternalDataContainer m_internalDatas;

};

}
