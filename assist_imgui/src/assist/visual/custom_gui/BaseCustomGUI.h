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

    Params<std::string > d_name;
    Params<size_t> d_window_id;

    BaseCustomGUI()
    : d_name(_init("name", "Name"))
    , d_window_id(_init("window", "Window id")) {
        setDefaultName();
    }

    ~BaseCustomGUI() override {}

    virtual void setDefaultName() {
        setName(getClassName() + "_" + std::to_string((size_t) this));
    }

    inline void setName(const std::string name) { d_name.setValue(name); }

    const std::string & getName() const { return d_name.getValue(); }

	virtual std::string getClassName() const final { return core::helper::NameDecoder::decodeClassName(typeid(*this));	}

    // Every GUI exposes a human-readable description. New GUI classes should
    // override this method; older classes keep a useful explicit fallback.
    virtual const char * description() const { return "No description provided"; }
    virtual bool isAvailable() const { return true; }

    virtual void onDisplayChanged(bool) {}

    void setDisplayed(bool displayed) {
        if (m_displayed == displayed) return;
        m_displayed = displayed;
        onDisplayChanged(displayed);
    }

    int lastDrawFrame() const { return m_lastDrawFrame; }

    virtual void draw_from_window(MainWindow * mw) final {
        m_lastDrawFrame = ImGui::GetFrameCount();
        const bool available = isAvailable();
        setDisplayed(available);
        ImGuiID id = ImGui::GetID(this);
        ImGui::BeginChild(id, ImVec2(0, 0),false );
        if (available) draw(mw);
        else ImGui::TextDisabled("Complete the acquisition plane and stop a recorded movement in step 1 first.");
        testKeys();
        ImGui::EndChild();
    }

    void setWindowId(size_t l) { d_window_id.setValue(l); }

    size_t getWindowId() const { return d_window_id.getValue(); }

    virtual void testKeys() {
        auto & s = MenuBar::getShortCut();
        for (auto it=s.cbegin();it!=s.cend();it++) {
            if(testCtrl_plus_Key(it->first)) it->second();
        }
    }

protected:
    virtual void draw(MainWindow *) = 0;
private:
    bool m_displayed = false;
    int m_lastDrawFrame = -1;
};

class CustomGuiContext;

class CustomGuiContainer : public core::InternalData, public core::CreationCallbackNotifyer {
public:
    typedef std::shared_ptr<CustomGuiContainer> SPtr;

    CustomGuiContainer();

    const std::vector<std::shared_ptr<BaseCustomGUI> > & getCustomGui();

    void del_custom_gui(BaseCustomGUI* g);

    void clear_custom_gui();

    template<class T>
    T* createCustomGUI() {
        std::shared_ptr<T> res(new T());
        addCustomGui(res);
        return res.get();
    }

    BaseCustomGUI* createCustomGUI(const std::string & cam_type);

    CustomGuiContext * getContext() { return m_context; }

    void draw_default_gui(MainWindow *mw);
    BaseCustomGUI * draw_available_gui(MainWindow *mw);

private:
    std::vector<std::shared_ptr<BaseCustomGUI> > m_custom_gui;
    CustomGuiContext * m_context;

    void addCustomGui(BaseCustomGUI::SPtr g);
};

}
