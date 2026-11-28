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
#include <assist/visual/custom_gui/PluginGuiCatalog.h>
#include <assist/ast/AstParser.h>
#include <assist/ast/AstFactory.h>

namespace assist::ast {

namespace AST_CustomGui {

    void create_custom_gui(visual::CustomGuiContainer* cg, AstElement * elmt) {
        auto parent = elmt->as<AstInternalDataElement>();
        if (!parent) return;

        const std::string className = parent->getClassName();
        visual::BaseCustomGUI* gui = nullptr;
        if (visual::CustomGUIFactory::getEntries().contains(className)) {
            gui = cg->createCustomGUI(className);
        } else {
            // A view file may refer to a GUI whose implementation plugin is
            // not part of the executable. Resolve the generic [gui] manifest
            // declaration before instantiating it (not one frame later through
            // the general autoload pass).
            for (const auto& entry : visual::PluginGuiCatalog::entries()) {
                if (entry.className != className) continue;
                gui = visual::PluginGuiCatalog::create(entry, cg, 0);
                if (gui) break;
            }
        }
        if (!gui && visual::CustomGUIFactory::getEntries().contains(className))
            gui = cg->createCustomGUI(className);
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

    static const bool pluginInitialized = []() {
        AstLoadFactory::add<visual::CustomGuiContainer>(&load);
        AstSaveFactory::add<visual::CustomGuiContainer>(&save);
        return true;
    }();

}


}
