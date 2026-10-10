#pragma once

#include <string>
#include <vector>

namespace assist::visual {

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
    virtual bool hierarchyIsBlock() const { return !hierarchyChildren().empty(); }
};

// Shared recursion/filtering, no model traversal registry or SOFA coupling.
bool hierarchy_matches(const ImGuiHierarchyNode& item,
                       const std::string& lowercase_filter);

} // namespace assist::visual
