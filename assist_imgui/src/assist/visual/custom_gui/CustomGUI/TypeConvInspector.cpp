#include <assist/visual/custom_gui/CustomGUI/TypeConvInspector.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual {

int TypeConvInt = CustomGUIFactory::RegisterClass()
.add<TypeConvInspector>("Gui for inspection typeconv in the factory");

}
