#pragma once

#include <memory>
#include <string>
#include <assist/core/visual/MainWindow.h>
#include <imgui.h>

class ImGuiContext;

namespace assist::visual {

class ImGuiMainWindow : public visual::MainWindow {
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

		inline static bool comboSelection(const std::vector<std::string> & input, unsigned & preview, std::string comboText)
		{

			// Create the dropdown list
			// Using the generic BeginCombo() API, you have full control over how to display the combo contents.
			// (your selection data could be an index, a pointer to the object, an id for the object, a flag intrusively
			// stored in the object itself, etc.)
			unsigned item_current_idx = preview; // Here we store our selection data as an index.
			bool hasSelected = false;
			const char* combo_preview_value = input[preview].c_str();  // Pass in the preview value visible before opening the combo (it could be anything)
			if (ImGui::BeginCombo(comboText.c_str(), combo_preview_value, 0))
			{
				for (unsigned n = 0; n < input.size(); n++)
				{
					const bool is_selected = (item_current_idx == n);
					if (ImGui::Selectable(input[n].c_str(), is_selected))
					{
						item_current_idx = n;
						hasSelected = true;
					}

					// Set the initial focus when opening the combo (scrolling + keyboard navigation focus)
					if (is_selected)
						ImGui::SetItemDefaultFocus();
				}
				ImGui::EndCombo();
			}
			preview = item_current_idx;
			return hasSelected;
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




class GuiInternalData : public core::InternalDataWithParams
{
public:
	GuiInternalData() = default;
	virtual ~GuiInternalData() = default;

	virtual void draw(core::Context*) = 0;
};

}

