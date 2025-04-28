#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/visual/custom_gui/CustomGUI/CustomGuiContext.h>

namespace assist::visual {


CustomGui::CustomGui() {
    m_context = createCustomGUI<CustomGuiContext>();
}

const std::vector<std::shared_ptr<BaseCustomGUI> > & CustomGui::getCustomGui() {
    return m_custom_gui;
}

void CustomGui::clear_custom_gui() {
    m_custom_gui.clear();
    m_context = createCustomGUI<CustomGuiContext>();
}

void CustomGui::del_custom_gui(BaseCustomGUI* g) {
    for (auto it = m_custom_gui.begin();it!=m_custom_gui.end();it++) {
        if ((*it).get() == g) {
            m_custom_gui.erase(it);
            return;
        }
    }
}

void CustomGui::addCustomGui(BaseCustomGUI::SPtr g) {
    callback_created(g.get(),typeid(*g.get()));
    m_custom_gui.push_back(g);
}

BaseCustomGUI* CustomGui::createCustomGUI(const std::string & cam_type,const std::map<std::string,std::string> & params) {
    if (cam_type == "CustomGuiContext") {
        for (auto it=params.cbegin();it!=params.cend();it++) {
            m_context->setAttribute(it->first.c_str(),it->second.c_str());
        }
        return m_context;
    } else {
        auto it = CustomGUIFactory::getFactory()->m_classEntry.find(cam_type);
        if (it == CustomGUIFactory::getFactory()->m_classEntry.end())
        {
            std::cerr << "Cannot create GUI of type " << cam_type << " is not registered in the GUI factory !!! "
                      << std::endl;
            return NULL;
        }
        auto res = it->second.getCreator()->createCustomGUI();
        for (auto it=params.cbegin();it!=params.cend();it++) {
            res->setAttribute(it->first.c_str(),it->second.c_str());
        }

        addCustomGui(BaseCustomGUI::SPtr(res));

        return res;
    }
}




}
