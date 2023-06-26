#include <assist/core/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/Context.h>
#include <assist/core/visual/BaseImWindow.h>

namespace assist::visual {

void BaseCustomGUI::setWindow(BaseImWindow * w) {
    if (m_window)
        m_window->remove_custom_gui(this);

    if (w) {
        w->add_custom_gui(this);
        p_window.setValue(w->getName());
    } else {
        p_window.setValue("");
    }

    m_window = w;
}

}
