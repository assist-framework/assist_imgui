#include <assist/ast/custom_gui/AstGui.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual::imgui {

int AstGuiInt = visual::CustomGUIFactory::RegisterClass()
.add<AstGui>("Custom gui to inspect registered factories");

}
