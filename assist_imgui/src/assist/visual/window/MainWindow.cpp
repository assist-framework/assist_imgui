#include <assist/visual/window/MainWindow.h>
#include <assist/visual/custom_gui/MainMenuBar.h>

namespace assist::visual {

static WindowBackend * s_backend = NULL;
static std::set<MainWindow::WindowBackendCallback *> s_callback;
static MainWindow * s_active_window = NULL;

WindowBackend * MainWindow::getBackend() { return s_backend; }

void MainWindow::setBackend(WindowBackend * b) {
    s_backend = b;

    for (auto it=s_callback.cbegin();it!=s_callback.cend();it++)
        (*it)->callback_backend(s_backend);
}

void MainWindow::addWindowBackendCallback(WindowBackendCallback * l) {
    s_callback.insert(l);
}

MainWindow * MainWindow::getActiveWindow() {
    return s_active_window;
}

void MainWindow::draw_window() {
    s_active_window = this;
    draw_begin();
        auto menu = core::Context::getRootContext()->internalData().get_or_create<visual::MenuBar>();
        menu->draw_menu(s_active_window);
        draw_content();
    draw_end();
    s_active_window = NULL;
}

}
