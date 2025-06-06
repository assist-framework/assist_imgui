#pragma once

#include <memory>
#include <vector>
#include <memory>

#include <assist/core/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/vector.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <imfilebrowser.h>
#include <assist/core/internaldata/SaveStatus.h>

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

static visual::BaseWidget::SPtr get_widget(core::BaseParams::SPtr d) {
    auto w = d->internalData().get<visual::BaseWidget>();
    if (w!=NULL) return w;

    auto widget = visual::WidgetFactory::getFactory()->create(d);
    if (widget != NULL) {
        d->internalData().set<visual::BaseWidget>(widget);
        return widget;
    } else {
        auto widget = visual::BaseWidget::SPtr(new visual::GenericDataWidget(d));
        d->internalData().set<visual::BaseWidget>(widget);
        return widget;
    }
}

static void save_status_controller(const char * name, core::SaveStatus * save_status) {
    if (save_status->getMode() == core::SaveStatus::MODE_SAVE_LOADED) ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(255,255,0,255)) ;
    else if (save_status->getMode() == core::SaveStatus::MODE_FORCE_SAVE) ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(0,255,0,255)) ;
    else if (save_status->getMode() == core::SaveStatus::MODE_FORCE_NOSAVE) ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(255,0,0,255)) ;
    else ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(255,255,255,255)) ;

    if (ImGui::Button(name)) {
        save_status->change_mode();
    }


    ImGui::PopStyleColor() ;
}

static inline void draw_selection(core::BaseParams::SPtr d,const char * label = NULL) {
    ImGuiID id = (size_t) (long) d.get();

    ImGui::BeginChild(id,ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle|ImGuiChildFlags_ResizeY);

    bool show_widget = false;
    ImGui::PushItemWidth(10);
    if (ImGui::TreeNodeEx("",0)) {
        show_widget = true;
    }
    ImGui::PopItemWidth();
    ImGui::SameLine();

    const char * text = (label == NULL) ? d->getName().c_str() : label;

    auto save = (d->internalData().get<core::SaveStatus>());
    if (save == NULL)  {
        if (ImGui::Button(text)) {
            d->internalData().create<core::SaveStatus,core::DefaultSaveStatus>();
        }
    } else {
        save_status_controller(text,save.get());
    }

    ImGui::Separator();

    if (show_widget) {
        auto widget = get_widget(d);
        if (widget) widget->draw_widget(0,0);

        ImGui::TreePop(); // for the hidden tree push above
    }


    ImGui::EndChild();
}

}
