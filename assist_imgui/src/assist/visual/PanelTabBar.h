#pragma once

#include <assist/visual/imgui.h>
#include <algorithm>

namespace assist::visual {

// Keep the panel action at the right edge even when a short tab bar does
// not fill the row. Reserve space for it without narrowing the tab contents.
inline bool beginPanelTabBar(const char* id, ImGuiTabBarFlags flags,
                            bool& collapse, const char* tooltip) {
    auto* window = ImGui::GetCurrentWindow();
    collapse = false;
    if (window->SkipItems) return false;
    const ImVec2 rowStart = ImGui::GetCursorScreenPos();
    const float right = window->WorkRect.Max.x;
    const float buttonX = std::max(rowStart.x, right - ImGui::GetFrameHeight());
    ImGui::SetCursorScreenPos(ImVec2(buttonX, rowStart.y));
    ImGui::PushID(id);
    collapse = ImGui::ArrowButton("##CollapsePanel", ImGuiDir_Left);
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal))
        ImGui::SetTooltip("%s", tooltip);
    ImGui::PopID();
    ImGui::SetCursorScreenPos(rowStart);

    // BeginTabBar snapshots WorkRect into its header rectangle. Restore it
    // immediately so controls drawn inside the selected tab use the full width.
    window->WorkRect.Max.x = std::max(rowStart.x + 1.0f,
                                    buttonX - ImGui::GetStyle().ItemInnerSpacing.x);
    const bool open = ImGui::BeginTabBar(id, flags);
    window->WorkRect.Max.x = right;
    return open;
}

}
