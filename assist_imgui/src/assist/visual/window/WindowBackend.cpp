#include <assist/visual/window/WindowBackend.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>


namespace assist::visual {

void WindowBackend::clearCustomGui() {
    for (auto it=m_custom_gui.begin();it!=m_custom_gui.cend();it++) {
        delete *it;
    }
    m_custom_gui.clear();
}

void WindowBackend::add_custom_gui(BaseCustomGUI* g) {
    m_custom_gui.insert(g);
}

void WindowBackend::del_custom_gui(BaseCustomGUI* g) {
//    MainWindow::getBackend()->del_custom_gui_from_windows(g);
    m_custom_gui.erase(g);
//    delete g;
}

}

