#include <assist/visual/custom_gui/BaseCustomGUI.h>

namespace assist::visual {

std::vector<std::shared_ptr<BaseCustomGUI> > s_custom_gui;

const std::vector<std::shared_ptr<BaseCustomGUI> > & BaseCustomGUI::getCustomGui() {
    return s_custom_gui;
}

void BaseCustomGUI::clear_custom_gui() {
    s_custom_gui.clear();
}

void BaseCustomGUI::del_custom_gui(BaseCustomGUI* g) {
    for (auto it = s_custom_gui.begin();it!=s_custom_gui.end();it++) {
        if ((*it).get() == g) {
            s_custom_gui.erase(it);
            return;
        }
    }
}

void BaseCustomGUI::addCustomGui(BaseCustomGUI::SPtr g) {
    s_custom_gui.push_back(g);
}

BaseCustomGUI * BaseCustomGUI::getCustomGuiFromId(long id) {
    for (unsigned i=0;i<s_custom_gui.size();i++) {
        if (s_custom_gui[i]->getId() == id) return s_custom_gui[i].get();
    }

    std::cerr << "Cannot find custom_gui with id " << id << std::endl;
    return NULL;
}

}
