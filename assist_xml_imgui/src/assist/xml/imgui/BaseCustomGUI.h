#pragma once

#include <assist/core/helper/NameDecoder.h>
#include <assist/visual/Utils.h>
#include <assist/visual/widget/WidgetData.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/visual/window/MainWindow.h>
#include <assist/core/model/InternalData.h>
#include <assist/visual/Utils.h>
#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/xml/XmlLoader.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml {

namespace XML_BaseCustomGUI {

    bool load(visual::BaseCustomGUI* v, TreeElement * parent) {
        for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
            if (auto p = v->getParam((*it)->Value())) {
                xml::XMLLoadFactory::invoke(p,parent);
            } else {
                std::cerr << "NodeView has no attribute " << (*it)->Value() << ". cannot load attribute in node " << v->getName() << std::endl;
            }
        }

        return false;
    }

    //void CustomGui::saveToXml(CustomGui* cg, TreeElement * node) {
    //    TreeElement * menu_gui = TreeElement::create("CustomGui");
    //    for (auto it = m_custom_gui.cbegin();it != m_custom_gui.cend();it++) {
    //        TreeElement * component = TreeElement::create((*it)->getClassName());

    //        component->setAttribute("name", (*it)->getName().c_str());
    //        component->setAttribute("id", (*it)->getId());

    ////        saveCustomGui(*it, component);

    //        for (auto itd=(*it)->getParams().cbegin();itd!=(*it)->getParams().cend();itd++) {
    //            auto d = (*itd);
    //            component->setAttribute(d->getName(), d->getValueString());
    //        }

    //        (*it)->saveToXml(component);

    //        menu_gui->insertEndChild(component);
    //    }
    //    node->insertEndChild(menu_gui);
    //}

    //void CustomGui::createCustomGuiFromXml(TreeElement * e) {
    //    std::map<std::string,std::string> params;
    //    for (auto it=e->attributes().cbegin();it!=e->attributes().cend();it++) {
    //        if (it->first == "name") continue;
    //        if (it->first == "id") continue;

    //        params[it->first] = it->second;
    //    }

    //    BaseCustomGUI * CGUI = createCustomGUI(e->Value(),params);
    //    if (CGUI)  {
    //        if (e->Attribute("id")) {
    //            long id;
    //            e->getAttribute("id",id);
    //            CGUI->setId(id);
    //        }
    //        if (e->Attribute("name")) {
    //            std::string name;
    //            e->getAttribute("name",name);
    //            CGUI->setName(name);
    //        }

    //        for (auto it=e->attributes().cbegin(); it!=e->attributes().cend(); it++) {
    //            if (it->first == "id") continue;
    //            if (it->first == "name") continue;

    //            CGUI->setAttribute(it->first, it->second);
    //        }

    //        CGUI->loadFromXml(e);

    //    } else std::cerr << "Error cannot create custom GUI with type " << e->Value() << std::endl;
    //}

    bool save(visual::BaseCustomGUI * gui, TreeElement * currXmlElem) {
        for (auto itd=gui->getParams().cbegin();itd!=gui->getParams().cend();itd++) {
            auto d = (*itd);
            currXmlElem->setAttribute(d->getName(), d->getValueString());
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void)
    {
        xml::XMLLoadFactory::add<visual::BaseCustomGUI>(&load);
        xml::XMLSaveFactory::add<visual::BaseCustomGUI>(&save);
    }

}


}
