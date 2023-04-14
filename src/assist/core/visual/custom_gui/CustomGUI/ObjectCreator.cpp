#include <assist/core/visual/custom_gui/CustomGUI/ObjectCreator.h>
#include <assist/core/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual
{
	int ObjectCreatorInt = CustomGUIFactory::RegisterClass()
			.add<ObjectCreator>("ObjectCreator");
};
