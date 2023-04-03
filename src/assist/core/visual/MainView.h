#pragma once

#include <assist/core/visual/Utils.h>
#include <assist/core/visual/custom_gui/BaseMainGui.h>

namespace assist::visual {

class MainView : public BaseMainGUI {
public:

    MainView() = default;

	~MainView() = default;

    virtual bool draw(FlowView * fw) override
	{
		if(getDrawnObjects().empty())
			return false;
		auto mainViewID = ImGui::GetID("Main view");
		auto availableContentSize = ImGui::GetContentRegionAvail();
		ImGui::PushID(mainViewID);
		ImGui::BeginChild("Selection", availableContentSize,true,ImGuiWindowFlags_MenuBar );

		drawInternal(fw);

		ImGui::EndChild();
		ImGui::PopID();
		return true;

	}
};

}

