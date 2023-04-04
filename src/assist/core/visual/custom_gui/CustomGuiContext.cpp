#include <assist/core/visual/custom_gui/CustomGuiContext.h>
#include <assist/core/Context.h>

namespace assist::visual
{
	static CustomGuiContext* s_gui_context = NULL;

	CustomGuiContext* CustomGuiContext::getGUIContext()
	{
		if(!s_gui_context)
			s_gui_context = core::Context::getRootContext()->internalData().get_or_create<CustomGuiContext>();
		return s_gui_context;

	}
}