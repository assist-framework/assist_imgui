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
//#include <assist/core/visual/custom_gui/MainGUI/MainView.h>
//#include <assist/core/visual/custom_gui/MainGUI/LeftPane.h>

namespace assist::visual
{

class RightPane : public BaseMainGUI {
public:


	RightPane() = default;

	virtual bool draw(FlowView * fw) override
	{

		if( getDrawnObjects().empty())
		{
			ImGui::SetCursorPos(ImVec2(0,0));
			return false;
		}
		auto availableContentSize = ImGui::GetContentRegionAvail();

		ImGui::BeginChild("RightSelection", availableContentSize, true,ImGuiWindowFlags_MenuBar);

		drawInternal(fw);

		ImGui::EndChild();

		return true;


	}

};

}

