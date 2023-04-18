#include <assist/core/visual/custom_gui/CustomGuiContext.h>
#include <assist/core/Context.h>

namespace assist::visual
{
	CustomGuiContext* CustomGuiContext::getGUIContext()
	{
		return core::Context::getRootContext()->internalData().get_or_create<CustomGuiContext>();
	}
}