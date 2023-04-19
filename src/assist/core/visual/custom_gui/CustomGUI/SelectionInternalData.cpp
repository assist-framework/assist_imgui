#include <assist/core/visual/custom_gui/CustomGUI/SelectionInternalData.h>
#include <assist/core/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual
{
	int SelectionInternalDataInt = CustomGUIFactory::RegisterClass()
			.add<SelectionInternalData>("SelectionInternalData");
};
