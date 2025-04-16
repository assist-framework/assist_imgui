#include <assist/visual/custom_gui/CustomGUI/ContextCreator.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual {

int ContextCreatorInt = CustomGUIFactory::RegisterClass()
.add<ContextCreator>("Widget");

}
