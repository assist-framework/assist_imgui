#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual {

const std::vector<std::shared_ptr<BaseCustomGUI> > & CustomGui::getCustomGui() {
    return m_custom_gui;
}

void CustomGui::clear_custom_gui() {
    m_custom_gui.clear();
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
    m_custom_gui.push_back(g);
}

BaseCustomGUI * CustomGui::getCustomGuiFromId(long id) {
    for (unsigned i=0;i<m_custom_gui.size();i++) {
        if (m_custom_gui[i]->getId() == id) return m_custom_gui[i].get();
    }

    std::cerr << "Cannot find custom_gui with id " << id << std::endl;
    return NULL;
}

BaseCustomGUI* CustomGui::createCustomGUI(const std::string & cam_type,const std::map<std::string,std::string> & params) {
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
