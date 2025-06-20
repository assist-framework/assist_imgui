#include <assist/visual/imgui/XMLInspectorGui.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual::imgui {

int XMLInspectorGuiInt = visual::CustomGUIFactory::RegisterClass()
.add<XMLInspectorGui>("Widget");

}
