#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/custom_gui/CustomGUI/CustomGuiContext.h>

namespace assist::visual {

BaseCustomGUI::BaseCustomGUI()
: p_window(initParams(&p_window,"window","name of attached window")) {
//    CustomGuiContext::SPtr gui_ctx = core::Context::getRootContext()->internalData().get<CustomGuiContext>().lock();
//    if (gui_ctx) gui_ctx->add_custom_gui(this);
}

BaseCustomGUI::~BaseCustomGUI() {
//    CustomGuiContext::SPtr gui_ctx = core::Context::getRootContext()->internalData().get<CustomGuiContext>().lock();
//    if (gui_ctx) gui_ctx->del_custom_gui(this);
}



//    MainWindow * getWindow() { return m_window; }

//    void setWindow(MainWindow * w) {
//        if (m_window)
//            m_window->remove_custom_gui(this);

//        if (w) {
//            w->add_custom_gui(this);
//            p_window.setValue(w->getName());
//        } else {
//            p_window.setValue("");
//        }

//        m_window = w;
//    }
}
