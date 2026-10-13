#pragma once

#include <string>
#include <vector>

namespace assist::core { class InternalDataOwner; }

namespace assist::visual {

// A backend may supply children of a model owner without supplying any
// renderer/visual model. SOFA registers its native Node::child/object traversal
// here, independently from OpenGL and the Node Editor.
class ImGuiHierarchyChildrenProvider {
public:
    virtual ~ImGuiHierarchyChildrenProvider() = default;
    virtual bool childrenFor(core::InternalDataOwner* owner,
                             std::vector<core::InternalDataOwner*>& result) const = 0;
};
int register_hierarchy_children_provider(const ImGuiHierarchyChildrenProvider* provider);
bool hierarchy_model_children(core::InternalDataOwner* owner,
                              std::vector<core::InternalDataOwner*>& result);

// View-neutral, non-owning hierarchy contract. GUI implementations expose
// presentation children; the OpenGL adapter delegates to BaseVisualModel::getChilds.
// The returned pointers remain valid for the current traversal. The view owns
// selection, and each adapter owns its visual visibility semantics.
class ImGuiHierarchyNode {
public:
    virtual ~ImGuiHierarchyNode() = default;
    virtual const void* hierarchyId() const = 0;
    virtual std::string hierarchyName() const = 0;
    virtual std::string hierarchyType() const = 0;
    virtual std::vector<ImGuiHierarchyNode*> hierarchyChildren() const = 0;
    virtual bool hierarchyVisible() const = 0;
    virtual void setHierarchyVisible(bool visible) = 0;
    // An EmptyVisualModel represents a navigable object, not a renderable one.
    virtual bool hierarchyCanToggleVisibility() const { return true; }
    virtual bool hierarchyIsBlock() const { return !hierarchyChildren().empty(); }
};

// Abstract selection/inspection bridge. The common renderer owns click,
// double-click, arrow expansion, row and eye policies; each view retains only
// its native selection state, lifetime-aware popup and picking semantics.
class ImGuiNavigationActions {
public:
    virtual ~ImGuiNavigationActions() = default;
    virtual bool navigationSelected(const ImGuiHierarchyNode& node) const = 0;
    virtual void navigationSelect(ImGuiHierarchyNode& node) = 0;
    virtual void navigationOpenInspector(ImGuiHierarchyNode& node) = 0;
};

// Shared recursion/filtering; SOFA traversal is registered in the SOFA plugin.
bool hierarchy_matches(const ImGuiHierarchyNode& item,
                       const std::string& lowercase_filter);

} // namespace assist::visual
