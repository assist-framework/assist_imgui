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
#include <assist/core/visual/MainView.h>

namespace assist::visual {

class LeftPane : public BaseMainGUI {
public:

	core::Params<float> d_width;

    LeftPane()
	: d_width(initParams(&d_width,200.0f,"width","width"))
	{
		m_w = 800;
        m_rightPaneWidth = m_w*0.75;
//        m_leftPaneWidth_2 = w*0.5;
//        m_rightPaneWidth_2 = w*0.25;

//        m_steps = 0;
    }


    bool Splitter(bool split_vertically, float thickness, float* size1, float* size2, float min_size1, float min_size2, float splitter_long_axis_size = -1.0f)
    {
        using namespace ImGui;
        ImGuiContext& g = *GImGui;
        ImGuiWindow* window = g.CurrentWindow;
        ImGuiID id = window->GetID("##Splitter");
        ImRect bb;
        bb.Min = window->DC.CursorPos + (split_vertically ? ImVec2(*size1, 0.0f) : ImVec2(0.0f, *size1));
        bb.Max = bb.Min + CalcItemSize(split_vertically ? ImVec2(thickness, splitter_long_axis_size) : ImVec2(splitter_long_axis_size, thickness), 0.0f, 0.0f);
        return SplitterBehavior(bb, id, split_vertically ? ImGuiAxis_X : ImGuiAxis_Y, size1, size2, min_size1, min_size2, 0.0f);
    }


    virtual bool draw(FlowView * fw) override
	{

		if( getDrawnObjects().empty())
		{
			ImGui::SetCursorPos(ImVec2(0,0));
			return false;
		}
		auto *mainView = CustomGuiContext::getGUIContext()->internalData().get<MainView>();
//		{
		if(mainView && mainView->getDrawnObjects().size() )
		{
			std::cout<<"ADD SPLITTER"<<std::endl;
			std::cout<<"getDrawnObjects().size() : "<< getDrawnObjects().size()<<std::endl;
			Splitter(true, 4.0f, &(d_width.beginEdit()), &m_rightPaneWidth, 50.0f, 50.0f);
			ImGui::BeginChild("Selection", ImVec2(d_width.getValue(), 0), true);
		}
		else
			ImGui::BeginChild("Selection", ImVec2(0, 0), true);


		drawInternal(fw);

		ImGui::EndChild();

		if(mainView && mainView->getDrawnObjects().size())
			ImGui::SetCursorPos(ImVec2(d_width.getValue()+12.0f,0));

		return true;

//		}
//		else
//			ImGui::SetCursorPos(ImVec2(0,0));
	}



private:
//    int m_steps;


    float m_rightPaneWidth;
	float m_w;
//	std::unordered_map<BaseNodeGui *, bool> m_manuallySelectedNodes; //No need for shared pointed because if there is no nodeEditor, the item cannot be deleted;
};

}

