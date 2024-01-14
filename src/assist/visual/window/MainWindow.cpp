#include <assist/visual/window/MainWindow.h>

namespace assist::visual {

static WindowBackend * s_backend = NULL;

WindowBackend * MainWindow::getBackend() { return s_backend; }

void MainWindow::setBackend(WindowBackend * b) { s_backend = b; }

}
