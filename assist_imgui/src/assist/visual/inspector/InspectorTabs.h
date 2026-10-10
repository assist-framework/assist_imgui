#pragma once

#include <string>

namespace assist::core {
class BaseNode;
class InternalDataOwner;
}

namespace assist::visual {

// The view owns its presentation pointer; assist_imgui only receives an opaque
// handle so it never depends on OpenGL or node-editor implementation classes.
// Generic model tabs are shared by popups and embedded inspectors.
struct InspectorContext {
    core::BaseNode* model = nullptr;
    std::string view_id;
    void* view_object = nullptr;
    // Optional external-framework object (not necessarily a BaseNode).
    void* data_object = nullptr;
    void (*draw_external_data)(void*) = nullptr;
    std::string display_name;
    std::string display_type;
};

// An external plugin may populate Data for a non-BaseNode owner. This is
// inspector extension only, never a source for hierarchy children.
using InspectorOwnerData = bool (*)(core::InternalDataOwner*, InspectorContext&);
int register_inspector_owner_data(InspectorOwnerData handler);
void resolve_inspector_owner_data(core::InternalDataOwner* owner,
                                  InspectorContext& context);


using InspectorTabVisible = bool (*)(const InspectorContext&);
using InspectorTabDraw = void (*)(const InspectorContext&);

// View extensions register once from their own plugin. This factory permits
// multiple additional tabs per viewer without changing assist_imgui.
int register_inspector_tab(const char* view_id, const char* title,
                           InspectorTabVisible visible, InspectorTabDraw draw);

// Uses the same Data, Logs, Info and registered view tabs in every host.
// Callers must ensure the model and view_object stay alive for this draw.
void draw_inspector_tabs(const InspectorContext& context);

} // namespace assist::visual
