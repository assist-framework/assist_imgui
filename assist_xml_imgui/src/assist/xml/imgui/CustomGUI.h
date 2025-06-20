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

void create_custom_gui(visual::CustomGui* cg, TreeElement::SPtr parent) {
    auto gui = cg->createCustomGUI(parent->Value());
    if (!gui) return;
    xml::XMLFactory::load(gui,parent);
}

bool load(visual::CustomGui* cg, TreeElement::SPtr e) {
    cg->clear_custom_gui();

    for (auto it=e->childs().cbegin();it!=e->childs().cend();it++) {
        create_custom_gui(cg,*it);
    }

    return true;
}

bool save(visual::CustomGui * gui, TreeElement::SPtr currXmlElem) {
    for (auto itd=gui->getParams().cbegin();itd!=gui->getParams().cend();itd++) {
        auto d = (*itd);
        currXmlElem->setAttribute(d->getName(), d->getValueString());
    }

    for (auto it=gui->getCustomGui().cbegin();it!=gui->getCustomGui().cend();it++) {
        TreeElement::SPtr gui = TreeElement::create((*it)->getClassName());
        xml::XMLFactory::save(*it,gui);
        currXmlElem->insertEndChild(gui);
    }

    return true;
}




}
