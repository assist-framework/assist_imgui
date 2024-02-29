#pragma once

#include <assist/core/helper/NameDecoder.h>
#include <assist/visual/Utils.h>
#include <assist/visual/widget/WidgetData.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/visual/window/MainWindow.h>

namespace assist::visual {

class BaseCustomGUI : public core::ParametricObject {
public :
	typedef std::shared_ptr<BaseCustomGUI> SPtr;

    Params<std::string> p_window;

    BaseCustomGUI()
    : p_window(initParams(&p_window,"window","name of attached window")) {
        setDefaultName();
    }

    virtual ~BaseCustomGUI() {
//        clearCustomGui();
        MainWindow::getBackend()->del_custom_gui_from_windows(this);
        MainWindow::getBackend()->del_custom_gui(this);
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
        core::helper::TreeElement::SPtr component = core::helper::TreeElement::create(getClassName());

        component->setAttribute("name", getName().c_str());

        for (auto itd=getParams().cbegin();itd!=getParams().cend();itd++) {
            auto d = (*itd);
            component->setAttribute(d->getName(), d->getValueString());
        }

        currXmlElem->insertEndChild(component);
    }

    virtual void notifySetWindow(MainWindow* mw) {
        if (mw) p_window.setValue(mw->getName());
    }

    inline void setName(const std::string name) { m_name = name; }

    const std::string & getName() const { return m_name; }

	virtual std::string getClassName() const final { return core::helper::NameDecoder::decodeClassName(typeid(*this));	}

    virtual void draw_from_window(MainWindow * mw) final {
        ImGuiID id((long) this);
        ImGui::BeginChild(id, ImVec2(0, 0),false );
        draw(mw);
        ImGui::EndChild();
    }

protected:
    std::string m_name;

    virtual void draw(MainWindow *) = 0;
};

}
