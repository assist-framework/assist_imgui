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


	bool Splitter(bool split_vertically, float thickness, float* size1, float* size2, float min_size1, float min_size2, float splitter_long_axis_size = -1.0f)
	{
		using namespace ImGui;
		ImGuiContext& g = *GImGui;
		ImGuiWindow* window = g.CurrentWindow;
		ImGuiID id = window->GetID("##SplitterR");
		ImRect bb;
		bb.Min = window->DC.CursorPos + (split_vertically ? ImVec2(*size1, 0.0f) : ImVec2(0.0f, *size1));
		bb.Max = bb.Min + CalcItemSize(split_vertically ? ImVec2(thickness, splitter_long_axis_size) : ImVec2(splitter_long_axis_size, thickness), 0.0f, 0.0f);
		return SplitterBehavior(bb, id, split_vertically ? ImGuiAxis_X : ImGuiAxis_Y, size1, size2, min_size1, min_size2, 0.0f);
	}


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
			Splitter(true, 4.0, &(d_width.beginEdit()), &m_leftPaneWidth, 200.0, 100.0);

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

