#include <assist/visual/navigation/NavigationRow.h>
#include <algorithm>
namespace assist::visual {
void draw_navigation_type_label(const char* name, const char* type, bool emphasize) {
    if ((!type || !*type) && !emphasize) return;
    const ImVec2 itemMin = ImGui::GetItemRectMin(), itemMax = ImGui::GetItemRectMax();
    const float labelX = itemMin.x + ImGui::GetTreeNodeToLabelSpacing();
    const char* displayName = name ? name : "";
    const ImVec2 nameSize = ImGui::CalcTextSize(displayName);
    const float typeX = labelX + nameSize.x +
                        (emphasize ? 2.0f : 0.0f) +
                        ImGui::GetStyle().ItemInnerSpacing.x;
    auto* dl = ImGui::GetWindowDrawList();
    if (emphasize && *displayName) {
        // The previous subpixel +0.75px overlay was often indistinguishable
        // from normal weight after font-atlas/pixel rounding. Draw at integer
        // offsets to make the weight visibly heavier without needing a theme-
        // specific bold font. The TreeNode remains the only interactive item.
        const float y = itemMin.y + std::max(0.0f, (itemMax.y-itemMin.y-nameSize.y)*0.5f);
        dl->PushClipRect(ImVec2(labelX,itemMin.y),ImVec2(typeX,itemMax.y),true);
        const ImU32 color = ImGui::GetColorU32(ImGuiCol_Text);
        dl->AddText(ImVec2(labelX+1.0f,y), color, displayName);
        dl->AddText(ImVec2(labelX,y+1.0f), color, displayName);
        dl->AddText(ImVec2(labelX+1.0f,y+1.0f), color, displayName);
        dl->PopClipRect();
    }
    if (!type || !*type || typeX >= itemMax.x) return;
    const ImVec2 size = ImGui::CalcTextSize(type);
    const float y = itemMin.y + std::max(0.0f, (itemMax.y-itemMin.y-size.y)*0.5f);
    dl->PushClipRect(ImVec2(typeX,itemMin.y),itemMax,true);
    dl->AddText(ImVec2(typeX,y),ImGui::GetColorU32(ImGuiCol_TextDisabled),type);
    dl->PopClipRect();
}
bool draw_navigation_eye(bool visible) {
    const float h = ImGui::GetTextLineHeight();
    const ImVec2 size(18.0f,h+2.0f), p = ImGui::GetCursorScreenPos();
    ImGui::InvisibleButton("##visibility",size);
    const bool clicked = ImGui::IsItemClicked();
    auto* dl = ImGui::GetWindowDrawList();
    const ImU32 col = ImGui::GetColorU32(visible?ImGuiCol_Text:ImGuiCol_TextDisabled);
    const ImVec2 center(p.x+size.x*.5f,p.y+size.y*.5f);
    const float rx=size.x*.38f,ry=size.y*.22f;
    dl->AddBezierCubic({center.x-rx,center.y},{center.x-rx*.45f,center.y-ry*1.6f},
                       {center.x+rx*.45f,center.y-ry*1.6f},{center.x+rx,center.y},col,1.4f);
    dl->AddBezierCubic({center.x-rx,center.y},{center.x-rx*.45f,center.y+ry*1.6f},
                       {center.x+rx*.45f,center.y+ry*1.6f},{center.x+rx,center.y},col,1.4f);
    if(visible) dl->AddCircleFilled(center,std::max(2.0f,ry*.55f),col,12);
    else dl->AddLine({center.x-rx*.9f,center.y+ry*1.5f},
                     {center.x+rx*.9f,center.y-ry*1.5f},col,1.6f);
    return clicked;
}

bool draw_navigation_row(ImGuiHierarchyNode& node, bool hasVisibleChildren,
                         ImGuiNavigationActions& actions) {
    const void* identity = node.hierarchyId();
    if (!identity) return false;
    const std::string name = node.hierarchyName();
    const std::string type = node.hierarchyType();
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow |
                               ImGuiTreeNodeFlags_DefaultOpen |
                               ImGuiTreeNodeFlags_SpanAvailWidth;
    if (actions.navigationSelected(node)) flags |= ImGuiTreeNodeFlags_Selected;
    if (!hasVisibleChildren)
        flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
    // Use the node's pointer ID as the TreeNode itself. On expansion
    // TreeNodeEx pushes that ID and the caller's TreePop pops it; an extra
    // PushID/PopID around this function would corrupt nested tree scope.
    const bool open = ImGui::TreeNodeEx(identity, flags, "%s", name.c_str());
    // Capture interaction immediately: the overlaid type is non-interactive.
    const bool clicked = ImGui::IsItemClicked(ImGuiMouseButton_Left);
    const bool doubleClicked = clicked && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left);
    const bool toggled = ImGui::IsItemToggledOpen();
    draw_navigation_type_label(name.c_str(), type.c_str(),
                               node.hierarchyIsBlock() || hasVisibleChildren);
    if (clicked && !toggled) actions.navigationSelect(node);
    if (doubleClicked) actions.navigationOpenInspector(node);

    ImGui::TableSetColumnIndex(1);
    // For leaves there is no TreeNode ID push; provide the eye with a stable
    // object-scoped ImGui ID in either open or closed state.
    ImGui::PushID(identity);
    if (node.hierarchyCanToggleVisibility()) {
        const bool visible = node.hierarchyVisible();
        if (draw_navigation_eye(visible)) node.setHierarchyVisible(!visible);
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal))
            ImGui::SetTooltip(visible ? "Hide in this view" : "Show in this view");
    } // Otherwise leave the eye column empty (no misleading inactive eye).
    ImGui::PopID();
    return open;
}

} // namespace assist::visual
