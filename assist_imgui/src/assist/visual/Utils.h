#pragma once

#include <vector>
#include <assist/core/model/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/vector.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <imfilebrowser.h>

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
//            ImGui::PushID(input.data()+n);
            if (ImGui::Selectable((input[n].empty()) ? "None" : input[n].c_str(), is_selected))
            {
                item_current_idx = n;
                hasSelected = true;
            }
//            ImGui::PopID();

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

class ImguiClickParamUtils : public core::InternalData {
public:

    virtual ImVec4 getColor(core::BaseData *) = 0;

    virtual void change_mode(core::BaseData *) = 0;

};

static void save_status_controller(core::BaseData * d,const char * name, ImguiClickParamUtils * click) {
    ImGui::PushStyleColor(ImGuiCol_Text,click->getColor(d)) ;

    if (ImGui::Button(name)) {
        click->change_mode(d);
    }


    ImGui::PopStyleColor() ;
}

static inline void draw_tree_param(core::BaseData * d,const char * label = NULL) {
    ImGuiID id = (size_t) (long) d;

    ImGui::BeginChild(id,ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Borders|ImGuiChildFlags_FrameStyle|ImGuiChildFlags_ResizeY);

    bool show_widget = false;
    ImGui::PushItemWidth(10);
    ImGui::PushID(d);
    if (ImGui::TreeNodeEx("",0)) {
        show_widget = true;
    }
    ImGui::PopID();
    ImGui::PopItemWidth();
    ImGui::SameLine();

    const char * text = (label == NULL) ? d->getName() : label;

    auto click = core::RootContext::getRootContext()->internalData().get<ImguiClickParamUtils>();
    if (click == NULL)  {
        ImGui::Text("%s",text);
    } else {
        save_status_controller(d,text,click);
    }

    ImGui::Separator();

    if (show_widget) {
        const core::ParamsContainer* pc = core::helper::AbiCast::abi_dynamic_cast<core::ParamsContainer>(d->getValueVoid(),d->getDataTypeInfo());
        if (pc) {
            ImGui::Indent();
            for (auto p : pc->getParams()) {
                draw_tree_param(p);
            }
            ImGui::Unindent();
        }

        auto widget = get_widget(d);
        if (widget) widget->draw();

        ImGui::TreePop(); // for the hidden tree push above
    }


    ImGui::EndChild();
}


static inline void draw_tree_signal(core::BaseInternalSignal * sig) {
    std::string name = core::helper::NameDecoder::decodeFullName(sig->getSignalTypeInfo());
    if (ImGui::TreeNodeEx(name.c_str())) {
        const auto & requirements = sig->getInstalledRequirements();
        if (! requirements.empty()) {
    //        msg << "\t-Test Requirement on :" << std::endl;
            for (auto req: requirements) {
                ImGui::Text(" - [R] %s",core::helper::NameDecoder::decodeFullName(typeid(*req)).c_str());
            }
        }

        const auto & tasks = sig->getInstalledInputs();
        if (! tasks.empty()) {
    //        msg << "\t-Exec :" << std::endl;
            for (const auto & in: tasks) {
                ImGui::Text(" - [I] %s : %s",in->getTask()->getName(),core::helper::NameDecoder::decodeFullName(typeid(*in)).c_str());
            }
        }

        const auto & cb = sig->getInstalledCallbacks();
        if (! cb.empty()) {
            //        msg << "\t-Test Requirement on :" << std::endl;
            for (auto c: cb) {
                ImGui::Text(" - [C] %s",core::helper::NameDecoder::decodeFullName(typeid(*c)).c_str());
            }
        }
        ImGui::TreePop(); // for the hidden tree push above
    }
}

}
