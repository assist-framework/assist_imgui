#pragma once

#define IMGUI_DEFINE_MATH_OPERATORS
#include "../imgui/imgui.h"
// #include "../imgui/imgui_internal.h"

namespace ImGui {

    //these functions are small wrapper to maintain compatibility beween extlibs depending on imgui

    inline IMGUI_API ImGuiKey  GetKeyIndex(ImGuiKey key) { return key;}

    inline void PushAllowKeyboardFocus(bool ) {}

    inline void PopAllowKeyboardFocus() {}

}
