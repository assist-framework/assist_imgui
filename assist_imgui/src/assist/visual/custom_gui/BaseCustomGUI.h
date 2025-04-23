#pragma once

#include <assist/core/helper/NameDecoder.h>
#include <assist/visual/Utils.h>
#include <assist/visual/widget/WidgetData.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/visual/window/MainWindow.h>
#include <assist/core/model/InternalData.h>
#include <assist/visual/Utils.h>
#include <assist/visual/custom_gui/MainMenuBar.h>

namespace assist::visual {

class BaseCustomGUI : public core::ParamsContainer {
    friend class CustomGUIFactory;

public :
	typedef std::shared_ptr<BaseCustomGUI> SPtr;

    BaseCustomGUI()
    : m_id((long) this) {
        setDefaultName();
    }

    virtual ~BaseCustomGUI() {
        auto backend = core::Context::getRootContext()->internalData().get_or_create<Backend>();
        backend->remove_from_all_windows(this);
    }

    virtual void setDefaultName() {
        m_name = getClassName() + std::to_string((size_t) this);
    }

    inline void setName(const std::string name) { m_name = name; }

    const std::string & getName() const { return m_name; }

	virtual std::string getClassName() const final { return core::helper::NameDecoder::decodeClassName(typeid(*this));	}

    virtual void draw_from_window(MainWindow * mw) final {
        ImGuiID id((long) this);
        ImGui::BeginChild(id, ImVec2(0, 0),false );
        draw(mw);
        testKeys();
        ImGui::EndChild();
    }

    void setId(long l) { m_id = l; }

    long getId() const { return m_id; }

    // virtual void loadFromXml(core::helper::TreeElement::SPtr ) {}

    // virtual void saveToXml(core::helper::TreeElement::SPtr ) {}

    virtual void testKeys() {
        // //Save
        // if(testCtrl_plus_Key(ImGuiKey_S))
        // {
        //     if (! assist::core::helper::FileRepository::getScenePath().empty())
        //         doSave(assist::core::helper::FileRepository::getScenePath());
        // }
        auto & s = MenuBar::getShortCut();
        for (auto it=s.cbegin();it!=s.cend();it++) {
            if(testCtrl_plus_Key(it->first)) it->second();
        }
    }

protected:
    std::string m_name;
    long m_id;
    virtual void draw(MainWindow *) = 0;


    // inline void doSave(const std::string & scene) {
    //     assist::core::Context::getRootContext()->saveXML(scene);
    // }

};

class CustomGui : public core::InternalDataContainer::InternalData {
public:
    typedef std::shared_ptr<CustomGui> SPtr;

    const std::vector<std::shared_ptr<BaseCustomGUI> > & getCustomGui();

    void del_custom_gui(BaseCustomGUI* g);

    void clear_custom_gui();

    BaseCustomGUI * getCustomGuiFromId(long id);

    // virtual void loadFromXml(core::helper::TreeElement::SPtr );

    // virtual void saveToXml(core::helper::TreeElement::SPtr);

    BaseCustomGUI* createCustomGUI(const std::string & cam_type,const std::map<std::string,std::string> & params = std::map<std::string,std::string>());

private:
    std::vector<std::shared_ptr<BaseCustomGUI> > m_custom_gui;

    void addCustomGui(BaseCustomGUI::SPtr g);

    // void createCustomGuiFromXml(core::helper::TreeElement::SPtr e);

    // void saveCustomGui(BaseCustomGUI::SPtr gui, core::helper::TreeElement::SPtr currXmlElem);
};

}
