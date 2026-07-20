#include <assist/treeio/custom_gui/TreeIOLoadSaveGui.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual::imgui {

int TreeIOLoadSaveGuiInt = visual::CustomGUIFactory::RegisterClass()
.add<TreeIOLoadSaveGui>("Custom gui to inspect registered factories");

}
