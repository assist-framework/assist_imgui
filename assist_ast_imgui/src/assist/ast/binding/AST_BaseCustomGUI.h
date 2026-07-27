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
#include <assist/ast/AstParser.h>
#include <assist/ast/AstFactory.h>

namespace assist::ast {

namespace AST_BaseCustomGUI {

    bool load(visual::BaseCustomGUI* v, AstElement * elmt) {
        auto parent = elmt->as<AstInternalDataElement>();
        if (!parent) return false;

        for (auto attr : parent->getAttributes()) {
            if (auto p = v->getParam(attr.second->getName())) {
                AstLoadFactory::invoke(p,parent);
            } else {
                std::cerr << "BaseCustomGUI has no attribute '" << attr.first << "'. cannot load attribute in node " << v->getName() << std::endl;
            }
        }

        return false;
    }

    bool save(visual::BaseCustomGUI * gui, AstElement * elmt) {
        auto currElem = elmt->as<AstInternalDataElement>();
        if (!currElem) return false;

        for (auto d : gui->getParams()) {
            auto attr = AstAttribute::create(d->getName());
            attr->setValue(d->getValueString());
            currElem->addAttribute(attr);
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        AstLoadFactory::add<visual::BaseCustomGUI>(&load);
        AstSaveFactory::add<visual::BaseCustomGUI>(&save);
    }

}


}
