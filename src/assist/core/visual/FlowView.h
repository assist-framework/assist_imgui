#pragma once

#include <memory>
#include <vector>
#include <functional>
#include <memory>
#include <list>

#include <assist/core/Context.h>
#include <assist/core/model/Links.h>
#include <assist/core/visual/ImGuiWindow.h>
#include <assist/core/type/vector.h>
#include <assist/core/visual/Utils.h>
#include <assist/core/visual/custom_gui/BaseMainGui.h>


namespace assist::visual {



class FlowView : public ImGuiMainWindow::WindowFrame {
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

//    const std::vector<ed::NodeId> & selectedNodes() { return m_selectedNodes; }


private:


	core::Context * m_context;
	GuiItem* m_menubar;
	std::vector<BaseMainGUI* > m_guiItem;

};

}

