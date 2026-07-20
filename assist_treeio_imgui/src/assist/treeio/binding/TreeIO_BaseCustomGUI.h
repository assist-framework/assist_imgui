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

namespace TreeIO_BaseCustomGUI {

    bool load(visual::BaseCustomGUI* v, TreeElement * parent) {
        for (auto attr : parent->attributes()) {
            if (auto p = v->getParam(attr->Value())) {
                TreeIOLoadFactory::invoke(p,parent);
            } else {
                std::cerr << "BaseCustomGUI has no attribute " << attr->Value() << ". cannot load attribute in node " << v->getName() << std::endl;
            }
        }

        return false;
    }

    bool save(visual::BaseCustomGUI * gui, TreeElement * currElem) {
        for (auto d : gui->getParams()) {
            currElem->writeAttribute(d->getName(), d->getValueString());
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<visual::BaseCustomGUI>(&load);
        TreeIOSaveFactory::add<visual::BaseCustomGUI>(&save);
    }

}


}
