#include <assist/core/visual/custom_gui/CustomGUI/ContextInspector.h>
#include <assist/core/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual
{
	int ContextInspectorInt = CustomGUIFactory::RegisterClass()
			.add<ContextInspector>("Context");
};
