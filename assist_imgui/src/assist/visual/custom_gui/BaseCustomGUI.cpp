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

void CustomGui::loadFromXml(core::helper::TreeElement::SPtr e) {
    clear_custom_gui();

    for (auto it=e->childs().cbegin();it!=e->childs().cend();it++) {
        createCustomGuiFromXml(*it);
    }
}

void CustomGui::saveToXml(core::helper::TreeElement::SPtr node) {
    core::helper::TreeElement::SPtr menu_gui = core::helper::TreeElement::create("CustomGui");
    for (auto it = m_custom_gui.cbegin();it != m_custom_gui.cend();it++) {
        core::helper::TreeElement::SPtr component = core::helper::TreeElement::create((*it)->getClassName());

        component->setAttribute("name", (*it)->getName().c_str());
        component->setAttribute("id", (*it)->getId());

//        saveCustomGui(*it, component);

        for (auto itd=(*it)->getParams().cbegin();itd!=(*it)->getParams().cend();itd++) {
            auto d = (*itd);
            component->setAttribute(d->getName(), d->getValueString());
        }

        (*it)->saveToXml(component);

        menu_gui->insertEndChild(component);
    }
    node->insertEndChild(menu_gui);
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

void CustomGui::createCustomGuiFromXml(core::helper::TreeElement::SPtr e) {
    std::map<std::string,std::string> params;
    for (auto it=e->attributes().cbegin();it!=e->attributes().cend();it++) {
        if (it->first == "name") continue;
        if (it->first == "id") continue;

        params[it->first] = it->second;
    }

    BaseCustomGUI * CGUI = createCustomGUI(e->Value(),params);
    if (CGUI)  {
        if (e->Attribute("id")) {
            long id;
            e->getAttribute("id",id);
            CGUI->setId(id);
        }
        if (e->Attribute("name")) {
            std::string name;
            e->getAttribute("name",name);
            CGUI->setName(name);
        }

        for (auto it=e->attributes().cbegin(); it!=e->attributes().cend(); it++) {
            if (it->first == "id") continue;
            if (it->first == "name") continue;

            CGUI->setAttribute(it->first, it->second);
        }

        CGUI->loadFromXml(e);

    } else std::cerr << "Error cannot create custom GUI with type " << e->Value() << std::endl;
}

void CustomGui::saveCustomGui(BaseCustomGUI::SPtr gui, core::helper::TreeElement::SPtr currXmlElem) {
    core::helper::TreeElement::SPtr component = core::helper::TreeElement::create(gui->getClassName());

    component->setAttribute("name", gui->getName().c_str());
    component->setAttribute("id", gui->getId());

    for (auto itd=gui->getParams().cbegin();itd!=gui->getParams().cend();itd++) {
        auto d = (*itd);
        component->setAttribute(d->getName(), d->getValueString());
    }

    gui->saveToXml(component);

    currXmlElem->insertEndChild(component);
}


}
