#pragma once

#include <assist/visual/imgui.h>

namespace assist::visual {

// TreeNode owns row interaction; this helper only overlays presentation.
// 'emphasize' draws a slightly heavier name for structural hierarchy nodes.
void draw_navigation_type_label(const char* name, const char* type, bool emphasize = false);
bool draw_navigation_eye(bool visible);

} // namespace assist::visual
