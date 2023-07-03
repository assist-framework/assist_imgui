#pragma once

#include <assist/core/helper/NameDecoder.h>
#include <assist/core/visual/Utils.h>
#include <assist/core/visual/widget/WidgetData.h>
#include <assist/core/visual/widget/WidgetFactory.h>

namespace assist::visual {

class BaseImWindow;

class BaseCustomGUI : public core::InternalDataContainer::InternalDataWithParams {
public :
	typedef std::shared_ptr<BaseCustomGUI> SPtr;

    Params<std::string> p_window;

    BaseCustomGUI()
    : p_window(initParams(&p_window,"window","name of attached window"))
    , m_window(NULL){}

    BaseImWindow * getWindow() { return m_window; }

    void setWindow(BaseImWindow * w);

    virtual void setDefaultName() {
        m_name = getClassName() + std::to_string((size_t) this);
    }

    virtual void loadFromXml(TiXmlElement * loadedInternalData) {
        if (loadedInternalData->Attribute("name")){
            m_name = loadedInternalData->Attribute("name");
        }

        for (const TiXmlAttribute *attr = loadedInternalData->FirstAttribute(); attr != 0; attr = attr->Next()) {
            setAttribute(attr->Name(), attr->Value());
        }
    }

    virtual void saveToXml(TiXmlElement&  currXmlElem) {
        currXmlElem.SetAttribute("name", getName().c_str());

        for (auto itd=getParams().cbegin();itd!=getParams().cend();itd++) {
            auto d = (*itd);
            currXmlElem.SetAttribute(d->getName(), d->getValueString());
        }
    }

    inline void setName(const std::string name) { m_name = name; }

    virtual const std::string & getName() const override final { return m_name; }

	virtual std::string getClassName() const final { return core::helper::NameDecoder::decodeClassName(typeid(*this));	}

    virtual void draw_from_window() final {
        ImGui::BeginChild(getName().c_str(), ImVec2(0, 0),false );
        draw();
        ImGui::EndChild();
    }

//    virtual void nodesDuplicated(std::unordered_map<core::TaskNode*,core::TaskNode*> /*taskParentChildMap*/,
//                                 std::unordered_map<core::BaseDataNode*,core::BaseDataNode*> /*dataParentChildMap*/) {}

//    virtual void newObjectCreated(core::BaseNode* /*node*/) {}

private:
    virtual void draw() = 0;

    BaseImWindow * m_window;
};

}
