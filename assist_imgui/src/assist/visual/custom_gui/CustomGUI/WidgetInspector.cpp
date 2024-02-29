#include <assist/visual/custom_gui/CustomGUI/WidgetInspector.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual {

int WidgetInspectorInt = CustomGUIFactory::RegisterClass()
.add<WidgetInspector>("Widget");

}
