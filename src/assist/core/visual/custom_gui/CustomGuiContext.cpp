#include <assist/core/visual/custom_gui/CustomGuiContext.h>

namespace assist::visual
{
	static CustomGuiContext* s_gui_context = NULL;

	CustomGuiContext* CustomGuiContext::getGUIContext()
	{
		if(!s_gui_context)
			s_gui_context = new CustomGuiContext;
		return s_gui_context;

	}
}