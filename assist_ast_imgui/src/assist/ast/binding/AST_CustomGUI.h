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

namespace AST_CustomGui {

    void create_custom_gui(visual::CustomGuiContainer* cg, AstElement * elmt) {
        auto parent = elmt->as<AstInternalDataElement>();
        if (!parent) return;

        auto gui = cg->createCustomGUI(parent->getClassName());
        if (!gui) return;
        AstLoadFactory::invoke(gui,parent);
    }

    bool load(visual::CustomGuiContainer* cg, AstElement * elmt) {
        auto parent = elmt->as<AstInternalDataElement>();
        if (!parent) return false;

        cg->clear_custom_gui();

        for (auto c : parent->getChilds()) {
            create_custom_gui(cg,c.get());
        }

        return true;
    }

    bool save(visual::CustomGuiContainer * gui, AstElement * elmt) {
        auto currElem = elmt->as<AstInternalDataElement>();
        if (!currElem) return false;

        for (auto d : gui->getParams()) {
            auto attr = AstAttribute::create(d->getName());
            attr->setValue(d->getValueString());
            currElem->addAttribute(attr);
        }

        for (auto it=gui->getCustomGui().cbegin();it!=gui->getCustomGui().cend();it++) {
            auto gui = AstInternalDataElement::create((*it)->getClassName());
            if (AstSaveFactory::invoke(*it,gui.get()))
                currElem->addChild(gui);
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        AstLoadFactory::add<visual::CustomGuiContainer>(&load);
        AstSaveFactory::add<visual::CustomGuiContainer>(&save);
    }

}


}
