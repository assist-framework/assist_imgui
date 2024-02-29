#include <assist/visual/window/MainWindow.h>

namespace assist::visual {

static WindowBackend * s_backend = NULL;
static MainWindow::WindowBackendCallback * s_callback = NULL;

WindowBackend * MainWindow::getBackend() { return s_backend; }

void MainWindow::setBackend(WindowBackend * b) {
    s_backend = b;
    if (s_callback) s_callback->callback_backend(s_backend);
}

void MainWindow::setWindowBackendCallback(WindowBackendCallback * l) {
    s_callback = l;
}

}
