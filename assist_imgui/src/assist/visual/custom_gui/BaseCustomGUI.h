#pragma once

#include <assist/core/helper/NameDecoder.h>
#include <assist/visual/Utils.h>
#include <assist/visual/widget/WidgetData.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/visual/window/MainWindow.h>

namespace assist::visual {

class BaseCustomGUI : public core::ParametricObject {
    friend class CustomGUIFactory;

public :
	typedef std::shared_ptr<BaseCustomGUI> SPtr;

    BaseCustomGUI()
    : m_id((long) this) {
        setDefaultName();
    }

    virtual ~BaseCustomGUI() {
        if (MainWindow::getBackend() == NULL) return;
        MainWindow::getBackend()->remove_from_all_windows(this);
    }

    virtual void setDefaultName() {
        m_name = getClassName() + std::to_string((size_t) this);
    }

    virtual void loadFromXml(core::helper::TreeElement::SPtr ) {}

    virtual void saveToXml(core::helper::TreeElement::SPtr) {}

    inline void setName(const std::string name) { m_name = name; }

    const std::string & getName() const { return m_name; }

	virtual std::string getClassName() const final { return core::helper::NameDecoder::decodeClassName(typeid(*this));	}

    virtual void draw_from_window(MainWindow * mw) final {
        ImGuiID id((long) this);
        ImGui::BeginChild(id, ImVec2(0, 0),false );
        draw(mw);
        ImGui::EndChild();
    }

    void setId(long l) { m_id = l; }

    long getId() const { return m_id; }

    static const std::vector<std::shared_ptr<BaseCustomGUI> > & getCustomGui();

    static void del_custom_gui(BaseCustomGUI* g);

    static void clear_custom_gui();

    static BaseCustomGUI * getCustomGuiFromId(long id);

protected:
    std::string m_name;
    long m_id;
    virtual void draw(MainWindow *) = 0;

private:
    static void addCustomGui(BaseCustomGUI::SPtr g);
};

}
