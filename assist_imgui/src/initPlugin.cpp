#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/visual/custom_gui/MainMenuBar.h>

namespace assist::visual {

static void initPlugin(void);
static void initPlugin(void) {
    core::RootContext::getRootContext()->internalData().get_or_create<CustomGuiContainer>();
    core::RootContext::getRootContext()->internalData().get_or_create<Backend>();
}

// Run at shared-library load on MSVC, Apple Clang and GCC alike.
static const bool imguiAutoregistered = []() {
    initPlugin();
    return true;
}();

}
