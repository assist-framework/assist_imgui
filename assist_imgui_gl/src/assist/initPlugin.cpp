#include <assist/visual/VisualFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/visual/window/MainWindow.h>
#include <filesystem>

namespace assist::visual {

static void tab_view_visual(gl::BaseVisualModel * visual) {
    visual::TabViewFactory::invoke(visual->getOwner());
}

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {

    visual::TabViewFactory::add<gl::BaseVisualModel>(&tab_view_visual);

}

}
