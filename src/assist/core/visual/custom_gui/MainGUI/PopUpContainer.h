#pragma once

#include <memory>

#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <utility>

#include <assist/core/model/Base.h>

#include <assist/core/visual/FlowView.h>
#include <assist/core/visual/widget/WidgetFactory.h>
#include <assist/core/helper/BackTrace.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/visual/Utils.h>
#include <imgui.h>
#include <imgui_internal.h>

#include <assist/core/visual/Utils.h>
#include <assist/core/visual/custom_gui/BaseMainGui.h>
#include <assist/core/visual/custom_gui/CustomGuiContext.h>
#include <assist/core/visual/custom_gui/MainGUI/MainView.h>

namespace assist::visual {

class PopUp : public BaseMainGUI {
public:

    PopUp() {}


    virtual bool draw(FlowView * fw) override
	{

		if( getDrawnObjects().empty())
		{
			return false;
		}
		auto & main_gui_items = getDrawnObjects();

		std::list<BaseCustomGUI* > objectToDelete;

		for (auto it = main_gui_items.begin(); it != main_gui_items.end(); ++it )
		{
			if(it->second)
			{
				if(ImGui::Begin((it->first->getName()).c_str(),&(it->second)))
				{
					it->first->draw(fw);
					ImGui::End();
				}
			}
			else
				objectToDelete.push_back(it->first);
		}

		for (auto it = objectToDelete.begin(); it != objectToDelete.end(); ++it )
		{
			delDrawnGUI(*it);
		}

		return true;
	}



private:
//    int m_steps;


    float m_rightPaneWidth;
	float m_w;
//	std::unordered_map<BaseNodeGui *, bool> m_manuallySelectedNodes; //No need for shared pointed because if there is no nodeEditor, the item cannot be deleted;
};

}

