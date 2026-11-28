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
    // (your selection data could be an index, a pointer to the object, an id of the object, a flag intrusively
    // stored in the object itself, etc.)
    unsigned item_current_idx = preview; // Here we store our selection data as an index.
    bool hasSelected = false;
    const char* combo_preview_value = input[preview].c_str();  // Pass in the preview value visible before opening the combo (it could be anything)
    if (ImGui::BeginCombo(comboText.c_str(), combo_preview_value, 0))
    {
        for (unsigned n = 0; n < input.size(); n++)
        {
            const bool is_selected = (item_current_idx == n);
            // Labels are presentation only: two distinct entries may legally
            // have the same name (for example two cameras named "Camera").
            // Scope each Selectable by its stable position in this combo so
            // Dear ImGui never treats homonyms as the same widget.
            ImGui::PushID(static_cast<int>(n));
            if (ImGui::Selectable((input[n].empty()) ? "None" : input[n].c_str(), is_selected))
            {
                item_current_idx = n;
                hasSelected = true;
            }
            ImGui::PopID();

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

    // Optional human-readable explanation of the effective persistence result.
    // Keep a default implementation so non-AST frontends implementing this
    // interface do not need to know about AST save semantics.
    virtual const char * getStatusText(core::BaseData *) { return nullptr; }
    virtual const char * getStatusTooltip(core::BaseData * d) { return getStatusText(d); }

};

inline ImguiClickParamUtils * get_save_status_utils() {
    auto * root = core::RootContext::getRootContext();
    return root ? root->internalData().get<ImguiClickParamUtils>() : nullptr;
}

// Draw the semantic persistence explanation without opening its own tooltip.
// This is deliberately shared by every ImGui host (tree/menu/OpenGL and the
// Node Editor) so save colors cannot acquire different meanings in each view.
inline bool draw_save_status_tooltip_content(core::BaseData * d, ImguiClickParamUtils * click = nullptr) {
    if (!d) return false;
    if (!click) click = get_save_status_utils();
    if (!click) return false;

    const char * summary = click->getStatusText(d);
    const char * tooltip = click->getStatusTooltip(d);
    const bool hasSummary = summary && summary[0] != '\0';
    const bool hasTooltip = tooltip && tooltip[0] != '\0';

    if (!hasSummary && !hasTooltip) {
        ImGui::TextDisabled("Save status description unavailable.");
        return false;
    }

    ImGui::PushTextWrapPos(ImGui::GetFontSize() * 32.0f);
    if (hasSummary)
        ImGui::TextUnformatted(summary);
    if (hasTooltip && (!hasSummary || tooltip != summary))
        ImGui::TextDisabled("%s", tooltip);
    ImGui::PopTextWrapPos();
    ImGui::Separator();
    ImGui::TextDisabled("Click to change save mode/color.");
    return true;
}

// Canonical save-state indicator. Every ImGui host uses this exact renderer so
// popup inspectors, the Node Editor side panel and the OpenGL inspector cannot
// drift in interaction, colors or tooltip semantics. The indicator is a hollow
// colored ring; alignRight places its hit box against the current content edge.
inline bool draw_save_status_indicator(core::BaseData * d,
                                       ImguiClickParamUtils * click = nullptr,
                                       bool alignRight = false) {
    if (!d) return false;
    if (!click) click = get_save_status_utils();

    const float hitSize = ImGui::GetFrameHeight();
    const float radius = std::max(3.5f, ImGui::GetFontSize() * 0.29f);
    if (alignRight) {
        const float remaining = ImGui::GetContentRegionAvail().x;
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(0.0f, remaining - hitSize));
    }

    ImGui::PushID(d);
    ImGui::InvisibleButton("##save_status", ImVec2(hitSize, hitSize));
    const bool hovered = ImGui::IsItemHovered();
    const bool clicked = ImGui::IsItemClicked(ImGuiMouseButton_Left);
    if (clicked && click)
        click->change_mode(d);

    const ImVec2 min = ImGui::GetItemRectMin();
    const ImVec2 max = ImGui::GetItemRectMax();
    const ImVec2 center((min.x + max.x) * 0.5f, (min.y + max.y) * 0.5f);
    const ImVec4 color = click ? click->getColor(d) : ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled);
    ImDrawList * drawList = ImGui::GetWindowDrawList();
    drawList->AddCircle(center, radius, ImGui::GetColorU32(color), 20, 2.0f);
    if (hovered) {
        ImVec4 halo = color;
        halo.w *= 0.35f;
        drawList->AddCircle(center, radius + 2.0f, ImGui::GetColorU32(halo), 20, 1.5f);
    }

    if (hovered && click) {
        ImGui::BeginTooltip();
        // Query after change_mode(): a click updates the explanation in the
        // same frame and describes the state that will actually be saved.
        draw_save_status_tooltip_content(d, click);
        ImGui::EndTooltip();
    }

    ImGui::PopID();
    return clicked;
}

// Canonical labelled save-state row used by popup/tree-style inspectors. The
// label stays on the left and the shared indicator is pinned to the right edge.
inline void save_status_controller(core::BaseData * d,const char * name, ImguiClickParamUtils * click = nullptr) {
    if (name && name[0] != '\0') {
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(name);
    }

    if (!d) return;
    ImGui::SameLine();
    draw_save_status_indicator(d, click, true);
}

static inline void draw_tree_param(core::BaseData * d,const char * label = NULL) {
    ImGuiID id = ImGui::GetID(d);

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
    save_status_controller(d, text);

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
