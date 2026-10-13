#pragma once

#include <assist/visual/imgui.h>
#include <assist/visual/navigation/NavigationTree.h>

namespace assist::visual {

// TreeNode owns row interaction; this helper only overlays presentation.
// 'emphasize' draws a slightly heavier name for structural hierarchy nodes.
void draw_navigation_type_label(const char* name, const char* type, bool emphasize = false);
bool draw_navigation_eye(bool visible);

// Requires an active two-column ImGui table. Returns whether children should
// render; the caller draws them and calls TreePop() when true.
bool draw_navigation_row(ImGuiHierarchyNode& node, bool hasVisibleChildren,
                         ImGuiNavigationActions& actions);

} // namespace assist::visual
