#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/visual/custom_gui/CustomGUI/CustomGuiContext.h>

namespace assist::visual {


CustomGuiContainer::CustomGuiContainer() {
    m_context = createCustomGUI<CustomGuiContext>();
}

const std::vector<std::shared_ptr<BaseCustomGUI> > & CustomGuiContainer::getCustomGui() {
    return m_custom_gui;
}

void CustomGuiContainer::clear_custom_gui() {
    m_custom_gui.clear();
    m_context = createCustomGUI<CustomGuiContext>();
}

void CustomGuiContainer::del_custom_gui(BaseCustomGUI* g) {
    for (auto it = m_custom_gui.begin();it!=m_custom_gui.end();it++) {
        if ((*it).get() == g) {
            m_custom_gui.erase(it);
            return;
        }
    }
}

void CustomGuiContainer::addCustomGui(BaseCustomGUI::SPtr g) {
    BaseCustomGUI * gui = g.get();
    const std::type_info & type = typeid(*gui);
    callback_created(gui,type);
    m_custom_gui.push_back(g);
}

BaseCustomGUI* CustomGuiContainer::createCustomGUI(const std::string & cam_type) {
    if (cam_type == "CustomGuiContext") {
        return m_context;
    } else {
        auto it = CustomGUIFactory::getFactory()->m_classEntry.find(cam_type);
        if (it == CustomGUIFactory::getFactory()->m_classEntry.end())
        {
            std::cerr << "Cannot create GUI of type " << cam_type << " is not registered in the GUI factory !!! "
                      << std::endl;
            return NULL;
        }
        // External application entries are visible in the GUI catalogue but
        // have no embedded GUI instance to create.
        if (!it->second.getCreator()) return nullptr;
        auto res = it->second.getCreator()->createCustomGUI();
        addCustomGui(BaseCustomGUI::SPtr(res));

        return res;
    }
}

void CustomGuiContainer::draw_default_gui(MainWindow * mw) {
    m_context->draw_from_window(mw);
}

BaseCustomGUI * CustomGuiContainer::draw_available_gui(MainWindow * mw) {
    return m_context->drawAvailableGuiSelector(mw);
}




}
