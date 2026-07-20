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
#include <assist/treeio/TreeIOParser.h>
#include <assist/treeio/TreeIOFactory.h>

namespace assist::treeio {

namespace TreeIO_CustomGui {

    void create_custom_gui(visual::CustomGui* cg, TreeElement * parent) {
        auto gui = cg->createCustomGUI(parent->Value());
        if (!gui) return;
        TreeIOLoadFactory::invoke(gui,parent);
    }

    bool load(visual::CustomGui* cg, TreeElement * e) {
        cg->clear_custom_gui();

        for (auto c : e->childs()) {
            create_custom_gui(cg,c);
        }

        return true;
    }

    bool save(visual::CustomGui * gui, TreeElement * currElem) {
        for (auto d : gui->getParams()) {
            currElem->writeAttribute(d->getName(), d->getValueString());
        }

        for (auto it=gui->getCustomGui().cbegin();it!=gui->getCustomGui().cend();it++) {
            TreeElement * gui = currElem->addChild((*it)->getClassName());
            TreeIOSaveFactory::invoke(*it,gui);
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<visual::CustomGui>(&load);
        TreeIOSaveFactory::add<visual::CustomGui>(&save);
    }

}


}
