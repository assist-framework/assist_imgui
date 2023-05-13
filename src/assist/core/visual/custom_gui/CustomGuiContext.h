#pragma once

#include <assist/core/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/visual/custom_gui/CustomGUIFactory.h>
#include <assist/core/model/Base.h>
#include <assist/core/helper/XmlLoader.h>
#include <assist/core/Utils.h>



namespace assist::visual
{

class CustomGuiContext : public core::InternalDataContainer::InternalDataWithParams, public virtual core::InternalDataOwner {
    friend class core::InternalDataContainer;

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

	virtual void loadFromXml(TiXmlElement * loadedInternalData) override
	{
		for (const TiXmlAttribute *attr = loadedInternalData->FirstAttribute(); attr != 0; attr = attr->Next())
			this->setAttribute(attr->Name(), attr->Value());


		for (TiXmlElement *e = loadedInternalData->FirstChildElement(); e != NULL; e = e->NextSiblingElement())
		{

			BaseCustomGUI * CGUI = CustomGUIFactory::getFactory()->createCustomGUI(e->Value());
			if (CGUI == NULL)
			{
				std::cerr << "Error cannot create custom GUI with type " << e->Value() << std::endl;
				continue;
			}

			for (const TiXmlAttribute * attr = e->FirstAttribute(); attr!=0; attr = attr->Next())
			{
				CGUI->setAttribute(attr->Name(),attr->Value());
			}

			setGUI(CGUI);

		}

	}

	virtual void saveToXml(TiXmlElement&  currXmlElem) override
	{

		TiXmlElement internalDataXml(this->getName());

		for (auto itdp = this->getParams().cbegin(); itdp != this->getParams().cend(); itdp++)
			internalDataXml.SetAttribute((*itdp)->getName(), (*itdp)->getValueString());

		for (auto it=m_guiItems.cbegin();it!=m_guiItems.cend();it++) {
			BaseCustomGUI * object = *it;

			TiXmlElement component(object->getClassName());

			for (auto itd=object->getParams().cbegin();itd!=object->getParams().cend();itd++) {
				auto d = (*itd);

				component.SetAttribute(d->getName(), d->getValueString());
			}
			internalDataXml.InsertEndChild(component);
		}


		currXmlElem.InsertEndChild(internalDataXml);
	}


	void delGUI(BaseCustomGUI* gui)
	{
		auto it = m_guiItems.find(gui);
		if( it != m_guiItems.end())
		{
			m_guiItems.erase(it);
			delete gui;
		}
    }

    const std::type_info& getTypeInfo() const {
        return typeid(*this);
    }

private:

    CustomGuiContext()
    : m_internalDatas(this) {}


	std::set<BaseCustomGUI* > m_guiItems;
	core::InternalDataContainer m_internalDatas;

};

}
