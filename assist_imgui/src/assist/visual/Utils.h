#pragma once

#include <algorithm>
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
    unsigned item_current_idx = preview; // Here we store your selection data as an index.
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

static inline ImguiClickParamUtils * get_save_status_controller()
{
    auto * root = core::RootContext::getRootContext();
    return root ? root->internalData().get<ImguiClickParamUtils>() : nullptr;
}

static void save_status_controller(core::BaseData * d,const char * name, ImguiClickParamUtils * click) {
    ImGui::PushStyleColor(ImGuiCol_Text,click->getColor(d)) ;

    if (ImGui::Button(name)) {
        click->change_mode(d);
    }


    ImGui::PopStyleColor() ;
}

// Shared Data inspector used by menus and generic TabView/popup renderers.
// Keep widgets lazy: querying/instantiating a specialized widget only happens
// after the user explicitly expands the Data row.
static inline void draw_data_inspector(core::BaseData * d, const char * label = nullptr)
{
    if (!d)
        return;

    ImGui::PushID(d);

    const char * text = label ? label : d->getName();
    const float status_width = ImGui::GetFrameHeight();
    bool opened = false;

    if (ImGui::BeginTable("##data_row", 2,
                          ImGuiTableFlags_SizingStretchProp |
                          ImGuiTableFlags_NoSavedSettings)) {
        ImGui::TableSetupColumn("##data_name", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("##data_status", ImGuiTableColumnFlags_WidthFixed,
                                status_width);
        ImGui::TableNextRow(ImGuiTableRowFlags_None, ImGui::GetFrameHeight());

        ImVec4 row_color = ImGui::GetStyleColorVec4(ImGuiCol_Header);
        row_color.w = std::min(row_color.w, 0.34f);
        ImGui::TableSetBgColor(
            ImGuiTableBgTarget_RowBg0,
            ImGui::ColorConvertFloat4ToU32(row_color));

        ImGui::TableSetColumnIndex(0);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.f, 1.f, 1.f, 1.f));
        opened = ImGui::TreeNodeEx(
            "##data_tree",
            ImGuiTreeNodeFlags_OpenOnArrow |
            ImGuiTreeNodeFlags_OpenOnDoubleClick |
            ImGuiTreeNodeFlags_SpanAvailWidth |
            ImGuiTreeNodeFlags_NoTreePushOnOpen,
            "%s",
            (text && *text) ? text : "<data>");
        ImGui::PopStyleColor();

        ImGui::TableSetColumnIndex(1);
        const float diameter = std::max(8.0f, ImGui::GetFontSize() * 0.58f);
        const float hit_size = std::max(diameter + 6.0f, ImGui::GetTextLineHeight());
        const float x = ImGui::GetCursorPosX()
                      + std::max(0.0f,
                                 (ImGui::GetContentRegionAvail().x - hit_size) * 0.5f);
        ImGui::SetCursorPosX(x);

        auto * click = get_save_status_controller();
        if (ImGui::InvisibleButton("##save_status", ImVec2(hit_size, hit_size)) && click)
            click->change_mode(d);

        const ImVec4 dot_color = click
                               ? click->getColor(d)
                               : ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled);
        const ImVec2 min = ImGui::GetItemRectMin();
        const ImVec2 max = ImGui::GetItemRectMax();
        const ImVec2 center((min.x + max.x) * 0.5f,
                            (min.y + max.y) * 0.5f);
        ImGui::GetWindowDrawList()->AddCircleFilled(
            center,
            diameter * 0.5f,
            ImGui::ColorConvertFloat4ToU32(dot_color),
            16);

        const bool hovered = ImGui::IsItemHovered();
        if (hovered) {
            ImGui::GetWindowDrawList()->AddCircle(
                center,
                diameter * 0.5f + 2.0f,
                ImGui::GetColorU32(ImGuiCol_ButtonHovered),
                16,
                2.0f);
        }

        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
            ImGui::BeginTooltip();
            ImGui::TextUnformatted("Scene save / persistence");
            ImGui::Separator();
            if (click) {
                ImGui::TextUnformatted("The dot color shows the current persistence mode.");
                ImGui::TextUnformatted("Click to cycle how this Data is handled when the scene is serialized.");
            } else {
                ImGui::TextUnformatted("No persistence controller is available for this Data.");
            }
            ImGui::EndTooltip();
        }

        ImGui::EndTable();
    }

    ImGui::Dummy(ImVec2(0.0f, 2.0f));

    if (opened) {
        ImGui::Indent(ImGui::GetTreeNodeToLabelSpacing());

        const core::ParamsContainer* pc = core::helper::AbiCast::abi_dynamic_cast<core::ParamsContainer>(
            d->getValueVoid(), d->getDataTypeInfo());
        if (pc) {
            for (auto * p : pc->getParams())
                draw_data_inspector(p);
        }

        ImGui::PushItemWidth(-1.0f);
        if (auto * widget = get_widget(d)) {
            widget->draw();
        } else {
            const std::string value = d->getValueString();
            if (!value.empty())
                ImGui::TextWrapped("%s", value.c_str());
            else
                ImGui::TextDisabled("No widget/value available.");
        }
        ImGui::PopItemWidth();

        ImGui::Unindent(ImGui::GetTreeNodeToLabelSpacing());
    }

    ImGui::PopID();
}

// Backward-compatible entry point used by the generic TabViewFactory and
// existing SOFA/ASSIST tree renderers. Keep it as a thin wrapper so popup
// windows and menus can converge on draw_data_inspector without duplicating UI.
static inline void draw_tree_param(core::BaseData * d,const char * label = NULL) {
    draw_data_inspector(d, label);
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
