#include <assist/core/visual/custom_gui/CustomGUI/SelectionInsight.h>
#include <assist/core/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual
{
	int SelectionInsightInt = CustomGUIFactory::RegisterClass()
			.add<SelectionInsight>("SelectionInsight");
};
