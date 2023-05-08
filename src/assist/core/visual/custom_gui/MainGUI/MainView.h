#pragma once

#include <assist/core/visual/Utils.h>
#include <assist/core/visual/custom_gui/BaseMainGui.h>
#include <assist/core/visual/custom_gui/MainGUI/RightPane.h>

namespace assist::visual {

class MainView : public BaseMainGUI {
public:
	core::Params<float> d_width;

    MainView()
			: d_width(initParams(&d_width,800.0f,"width","width"))
	{	}

	~MainView() = default;

	virtual bool draw(FlowView * fw) override
	{
		if(getDrawnObjects().empty())
			return false;
		float beginCursorX = ImGui::GetCursorPosX();


		auto *rightPane = fw->getContext()->internalData().get<RightPane>();
//		{
		if(rightPane && rightPane->getDrawnObjects().size() )
		{
			m_leftPaneWidth = ImGui::GetWindowWidth()-100-d_width.getValue()-beginCursorX;
            Splitter("##SplitterR", true, 4.0, &(d_width.beginEdit()), &m_leftPaneWidth, 200.0, 100.0);

			ImGui::BeginChild("MainSelection", ImVec2(d_width.getValue(), 0), true,ImGuiWindowFlags_MenuBar);
		}
		else
			ImGui::BeginChild("MainSelection", ImVec2(0, 0),true,ImGuiWindowFlags_MenuBar );

		drawInternal(fw);
		ImGui::EndChild();

		if(rightPane && rightPane->getDrawnObjects().size())
			ImGui::SetCursorPos(ImVec2(beginCursorX+d_width.getValue()+12.0f,0));


		return true;

	}

private:
	float m_leftPaneWidth;
	float m_w;

};

}

