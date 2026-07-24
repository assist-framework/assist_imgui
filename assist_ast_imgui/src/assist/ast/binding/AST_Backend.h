#pragma once

#include <memory>
#include <assist/core/model/Context.h>
#include <assist/visual/window/WindowBackend.h>
#include <assist/visual/widget/WidgetData.h>

#include <assist/visual/window/MainWindow.h>
#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/ast/AstFactory.h>
#include <assist/ast/binding/AST_InternalData.h>

namespace assist::ast {

namespace AST_Backend {

    bool load(assist::visual::Backend * mw, AstElement * elmt) {
        auto currElem = elmt->as<AstInternalDataElement>();
        if (! currElem) return false;

        for (auto c : currElem->getChilds()) {
            if (auto ast_backend = c->is<AstInternalDataElement>()) {
                if (ast_backend->getClassName() == mw->getBackend()->getClassName()) {
                    AstLoadFactory::invoke(mw->getBackend(),ast_backend);
                }
            }
        }

        return true;
    }

    bool save(assist::visual::Backend * backend, AstElement * elmt) {
        auto currElem = elmt->as<AstInternalDataElement>();
        if (! currElem) return false;

        AST_InternalData::save(backend,elmt);
        AstSaveFactory::invoke(backend->getBackend(),currElem);

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        AstLoadFactory::add<visual::Backend>(&load);
        AstSaveFactory::add<visual::Backend>(&save);
    }

}

}
