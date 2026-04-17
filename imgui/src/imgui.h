#pragma once

#define IMGUI_DEFINE_MATH_OPERATORS
#include "../imgui/imgui.h"

namespace ImGui {

    //these functions are small wrapper to maintain compatibility beween extlibs depending on imgui

    inline void PushAllowKeyboardFocus(bool ) {}

    inline void PopAllowKeyboardFocus() {}

}
