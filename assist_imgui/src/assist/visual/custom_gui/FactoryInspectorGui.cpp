#include <assist/visual/custom_gui/FactoryInspectorGui.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual::imgui {

int FactoryInspectorGuiInt = visual::CustomGUIFactory::RegisterClass()
.add<FactoryInspectorGui>("Custom gui to inspect registered factories");

}
