#include <assist/visual/window/MainWindow.h>
#include <assist/visual/custom_gui/MainMenuBar.h>

namespace assist::visual {

static WindowBackend * s_backend = NULL;
static MainWindow::WindowBackendCallback * s_callback = NULL;
static MainWindow * s_active_window = NULL;

WindowBackend * MainWindow::getBackend() { return s_backend; }

void MainWindow::setBackend(WindowBackend * b) {
    s_backend = b;
    if (s_callback) s_callback->callback_backend(s_backend);
}

void MainWindow::setWindowBackendCallback(WindowBackendCallback * l) {
    s_callback = l;
}

MainWindow * MainWindow::getActiveWindow() {
    return s_active_window;
}

void MainWindow::draw_window() {
    s_active_window = this;
    draw_begin();
        visual::MainMenuBar::getMenuBar()->draw_menu(s_active_window);
        draw_content();
    draw_end();
    s_active_window = NULL;
}

}
