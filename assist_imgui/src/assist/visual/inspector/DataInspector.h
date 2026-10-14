#pragma once

#include <assist/core/model/Base.h>

namespace assist::visual {

// Shared, view-independent model/Data inspector for menus and popup panels.
// Individual views may add presentation-specific tabs around these functions.
// Widgets are instantiated only when the corresponding Data row is expanded.
void open_data_inspector_popup(core::BaseData* data);
void draw_inspector_data(core::BaseData* data);
void draw_inspector_params(core::ParamsContainer* container,
                           core::BaseData* self_data = nullptr);
void draw_inspector_node_data(core::BaseNode* node);

} // namespace assist::visual
