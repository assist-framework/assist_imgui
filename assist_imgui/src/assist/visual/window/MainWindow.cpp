#include <assist/visual/window/MainWindow.h>
#include <assist/visual/custom_gui/MainMenuBar.h>

namespace assist::visual {

void MainWindow::draw_window() {
    getBackend()->beginWindow(this);
    draw_begin();
        auto menu = core::Context::getRootContext()->internalData().get_or_create<visual::MenuBar>();
        menu->draw_menu(this);
        draw_content();
    draw_end();
    getBackend()->endWindow();
}

Backend * MainWindow::getBackend() {
    return core::Context::getRootContext()->internalData().get_or_create<Backend>().get();
}

MainWindow * MainWindow::getActiveWindow() {
    return getBackend()->getActiveWindow();
}

}
