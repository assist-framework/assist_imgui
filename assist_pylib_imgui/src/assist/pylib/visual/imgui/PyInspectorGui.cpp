#include <assist/pylib/visual/imgui/PyInspectorGui.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual::imgui {

int PyInspectorGuiInt = visual::CustomGUIFactory::RegisterClass()
.add<PyInspectorGui>("Widget");

}
