#include <assist/gl/GLRenderingFrame.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::gl {

int GLRenderingFrameInt = visual::CustomGUIFactory::RegisterClass()
.add<GLRenderingFrame>("GLRenderingFrame");

}
