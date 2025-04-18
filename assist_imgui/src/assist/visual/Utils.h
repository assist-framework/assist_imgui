#pragma once

#include <memory>
#include <vector>
#include <functional>
#include <memory>
#include <list>

#include <assist/core/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/vector.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <imfilebrowser.h>
// #include <assist/visual/window/MainWindow.h>
// #include <assist/visual/window/ImguiWindow.h>

namespace assist::visual {

#define MINIMUM_SPLITTER_WIDTH 1

inline std::string to_lower(std::string s) {
    for(char &c : s)
        c = std::tolower(c);
    return s;
}

inline static bool comboSelection(const std::vector<std::string> & input, unsigned & preview, std::string comboText)
{

    if (input.empty())
        return false;

    if (preview>=input.size()) preview = 0;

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
            if (ImGui::Selectable((input[n].empty()) ? "None" : input[n].c_str(), is_selected))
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

class TemporaryPopUp
{
public:

	typedef std::shared_ptr<TemporaryPopUp> SPtr;

	TemporaryPopUp(std::function<bool()> drawFunc, std::string name) : m_drawFunction(drawFunc), m_name(name), m_draw(true) {}
	~TemporaryPopUp()
	{ std::cout<<"POPUP "<<getName()<<" deleting..."<<std::endl; };



	void draw()
	{
		if (!ImGui::Begin(m_name.c_str(), &m_draw))
		{
			ImGui::End();
			return;
		}
		m_draw &= m_drawFunction();
		ImGui::End();
	}

    const std::string & getName() const { return m_name; }

	bool closed() const { return !m_draw; }

	static SPtr create(std::function<bool()> drawFunc, std::string name) {return SPtr(new TemporaryPopUp(drawFunc,name));}

private:
	std::function<bool()> m_drawFunction;
	std::string m_name;
	bool m_draw;
};

class TemporaryPopUpContainer : public core::InternalDataContainer::InternalData
{
public:
	TemporaryPopUpContainer() = default;
	~TemporaryPopUpContainer() = default;

	void doCycle()
	{
		deletePopups();
		drawPopups();
	}

	void addPopup(std::function<bool()> drawFunc, std::string name)
	{
		for(auto popups : m_popups)
		{
			if (popups->getName() == name)
			{
				std::cout << "Popup wih name " << name << " already exists" << std::endl;
				return;
			}
		}
		std::cout << "Adding popup wih name " << name << std::endl;

		m_popups.insert(TemporaryPopUp::create(drawFunc,name));
	}

	void addPopup(TemporaryPopUp::SPtr popup)
	{
		for(auto popups : m_popups)
		{
			if (popups->getName() == popup->getName())
			{
				std::cout << "Popup wih name " << popup->getName() << " already exists" << std::endl;
				return;
			}
		}
		std::cout << "Adding popup wih name " << popup->getName() << std::endl;

		m_popups.insert(popup);
	}

	void removePopup(TemporaryPopUp::SPtr popup)
	{
		m_popups.erase(popup);
	}

private:

	void drawPopups() const
	{
		for(auto popup : m_popups)
			popup->draw();
	}

	void deletePopups()
	{
		std::set<TemporaryPopUp::SPtr> livingPopups;
		for(auto popup : m_popups)
		{
			if(!popup->closed())
				livingPopups.insert(popup);
		}
		m_popups = livingPopups;
	}

	std::set<TemporaryPopUp::SPtr> m_popups;

};

static inline bool Splitter(const char * splitter_name, bool split_vertically, float thickness, float* size1, float* size2, float min_size1, float min_size2, float splitter_long_axis_size = -1.0f)
{
    using namespace ImGui;
    ImGuiContext& g = *GImGui;
    ImGuiWindow* window = g.CurrentWindow;
    ImGuiID id = window->GetID(splitter_name);
    ImRect bb;
    bb.Min = window->DC.CursorPos + (split_vertically ? ImVec2(*size1, 0.0f) : ImVec2(0.0f, *size1));
    bb.Max = bb.Min + CalcItemSize(split_vertically ? ImVec2(thickness, splitter_long_axis_size) : ImVec2(splitter_long_axis_size, thickness), 0.0f, 0.0f);
    return SplitterBehavior(bb, id, split_vertically ? ImGuiAxis_X : ImGuiAxis_Y, size1, size2, min_size1, min_size2, 0.0f);
}


static inline bool testCtrl_plus_Key(ImGuiKey imKey)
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

static inline int InputTextCallback(ImGuiInputTextCallbackData* data) {
    if (data->EventFlag == ImGuiInputTextFlags_CallbackResize) {
        // Resize string callback
        std::string* str = (std::string*)data->UserData;
        IM_ASSERT(data->Buf == str->c_str());
        str->resize(data->BufTextLen);
        data->Buf = (char*)str->c_str();
    }
    return 0;
}

}
