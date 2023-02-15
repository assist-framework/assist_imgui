#pragma once

#include <memory>
#include <ros2/flow/visual/MainWindow.h>
#include <imgui.h>

class ImGuiContext;

namespace ros2::flow::visual {

class ImGuiMainWindow : public MainWindow {
public:

    class WindowFrame {
    public:

        virtual ~WindowFrame() {}

        virtual void imgui_frame(ImGuiMainWindow *) = 0;

		static bool testCtrl_plus_Key(ImGuiKey imKey)
		{
			static int s_state = 0;
			if( s_state == 0 )
			{
				if( ImGui::GetKeyPressedAmount(ImGuiKey_LeftCtrl,1000,1) || ImGui::IsKeyDown(ImGuiKey_LeftCtrl)
					|| ImGui::GetKeyPressedAmount(ImGuiKey_RightCtrl,1000,1) || ImGui::IsKeyDown(ImGuiKey_RightCtrl))
					s_state = 1;
			}
			if( s_state == 1 )
			{
				if(ImGui::GetKeyPressedAmount(imKey,1000,1))
					s_state = 2;
				else if(!ImGui::IsKeyDown(ImGuiKey_LeftCtrl) && !ImGui::IsKeyDown(ImGuiKey_RightCtrl))
					s_state = 0;
			}
			if( s_state == 2 )
			{
				s_state = 0;
				return true;
			}
			return false;
		}
    };

    ImGuiMainWindow(WindowFrame * f);

    virtual ~ImGuiMainWindow();

    virtual void draw() override;

    virtual bool init() override;

private:
    ImGuiContext* m_imguicontext;
    WindowFrame * m_frame;
};


class GuiInternalData : public InternalDataWithParams
{
public:
	GuiInternalData() = default;
	virtual ~GuiInternalData() = default;

	virtual void draw(Context*) = 0;
};

}

