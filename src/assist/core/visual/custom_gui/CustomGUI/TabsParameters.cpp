#include <assist/core/visual/custom_gui/CustomGUI/TabsParameters.h>
#include <assist/core/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual {

int GuiParametersInt = CustomGUIFactory::RegisterClass()
.add<GuiParameters>("TabsParameters");

}
