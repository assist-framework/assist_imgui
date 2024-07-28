#include <chrono>
#include <mutex>
#include <filesystem>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/visual/custom_gui/MainMenuBar.h>

namespace assist::visual {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    core::Context::getRootContext()->internalData().get_or_create<CustomGui>();
    core::Context::getRootContext()->internalData().get_or_create<Backend>();
}

}
