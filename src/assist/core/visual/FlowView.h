#pragma once

#include <memory>
#include <vector>
#include <functional>
#include <memory>
#include <list>

#include <assist/core/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/visual/ImGuiWindow.h>
#include <assist/core/type/vector.h>
#include <assist/core/visual/Utils.h>
#include <assist/core/visual/custom_gui/BaseMainGui.h>


namespace assist::visual {



class FlowView : public WindowFrame {
public:

    FlowView(core::Context * fc);

    virtual ~FlowView();

    void imgui_frame(ImGuiMainWindow *);

	void testKeys();

    void save(const std::string & filename);

    void load(const std::string & filename);

	void initVisu();

	void reinitVisu();

	core::Context * getContext() { return m_context; }

	void addPopUp(TemporaryPopUp* popup) { m_popups.push_back(std::shared_ptr<TemporaryPopUp>(popup)); }

	void addPopUp(std::function<bool()> func, std::string name) { m_popups.push_back(std::shared_ptr<TemporaryPopUp>(new TemporaryPopUp(func,name))); }

	void showCTXPopup(core::Context* ctx);

	std::shared_ptr<TemporaryPopUp> getPopup(std::string name)
    {
        for(auto pop : m_popups)
        {
            if(pop->getName() == name)
                return pop;
        }
        return NULL;
    }

	std::vector<BaseMainGUI* >& getGuiItems() { return m_guiItem; }

    std::map<core::BaseNode *, bool> & getSelectedNodes() { return m_selectedNodes; }
    void setSelectedNodes(std::map<core::BaseNode *, bool>& nodes) { m_selectedNodes = nodes; }


private:


	core::Context * m_context ;
	GuiItem* m_menubar;
	std::vector<BaseMainGUI* > m_guiItem;
	std::vector<std::shared_ptr<TemporaryPopUp> > m_popups;

    std::map<core::BaseNode *, bool> m_selectedNodes;


};

}

