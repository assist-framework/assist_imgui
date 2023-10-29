#pragma once

#include <assist/core/helper/NameDecoder.h>
#include <assist/visual/utils/Utils.h>
#include <assist/visual/widget/WidgetData.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/visual/MainWindow.h>

namespace assist::visual {

class BaseCustomGUI : public core::InternalDataContainer::InternalDataWithParams {
public :
	typedef std::shared_ptr<BaseCustomGUI> SPtr;

    Params<std::string> p_window;

    BaseCustomGUI()
    : p_window(initParams(&p_window,"window","name of attached window"))
    , m_window(NULL){}

    MainWindow * getWindow() { return m_window; }

    void setWindow(MainWindow * w) {
        if (m_window)
            m_window->remove_custom_gui(this);

        if (w) {
            w->add_custom_gui(this);
            p_window.setValue(w->getName());
        } else {
            p_window.setValue("");
        }

        m_window = w;
    }

    virtual void setDefaultName() {
        m_name = getClassName() + std::to_string((size_t) this);
    }

    virtual void loadFromXml(core::helper::TreeElement::SPtr loadedInternalData) {
        if (loadedInternalData->Attribute("name")){
            m_name = loadedInternalData->Attribute("name");
        }

        for (auto it=loadedInternalData->attributes().cbegin();it!=loadedInternalData->attributes().cend();it++) {
            setAttribute(it->first,it->second);
        }
    }

    virtual void saveToXml(core::helper::TreeElement::SPtr currXmlElem) {
        currXmlElem->setAttribute("name", getName().c_str());

        for (auto itd=getParams().cbegin();itd!=getParams().cend();itd++) {
            auto d = (*itd);
            currXmlElem->setAttribute(d->getName(), d->getValueString());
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

protected:

    virtual void draw() = 0;

    MainWindow * m_window;
};

}
