#include <assist/xml/imgui/custom_gui/XMLLoadSaveGui.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual::imgui {

int XMLLoadSaveGuiInt = visual::CustomGUIFactory::RegisterClass()
.add<XMLLoadSaveGui>("Custom gui to inspect registered factories");

}
