#pragma once

#include <memory>
#include <assist/core/model/Context.h>
#include <assist/visual/window/WindowBackend.h>
#include <assist/visual/widget/WidgetData.h>

#include <assist/visual/window/MainWindow.h>
#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/treeio/TreeIOFactory.h>

namespace assist::treeio {

namespace TreeIO_Backend {

    void loadBackend(assist::visual::Backend * mw,TreeElement * currElem) {
    //    TreeIOInternalDataLoading::SPtr loader(new TreeIOInternalDataLoading(currElem));
    //    mw->setInternalDataLoading(loader);

        for (auto c : currElem->childs()) {
            if (c->Value() == mw->getBackend()->getClassName()) {
                TreeIOLoadFactory::invoke(mw->getBackend(),c);
            }
        }

    }

    bool load(assist::visual::Backend * mw, TreeElement * currElem) {
        if (currElem == NULL) return false;
        loadBackend(mw,currElem);

        return true;
    }

    bool save(assist::visual::Backend * backend, TreeElement * currElem) {
        for (auto d : backend->getParams()) {
            currElem->writeAttribute(d->getName(), d->getValueString());
        }

        TreeIOSaveFactory::invoke(backend->getBackend(),currElem);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void)
    {
        TreeIOLoadFactory::add<visual::Backend>(&load);
        TreeIOSaveFactory::add<visual::Backend>(&save);
    }

}

// void loadWindowBackend(assist::visual::WindowBackend * mw, TreeElement * currElem) {}

// void saveWindowBackend(assist::visual::WindowBackend * backend, TreeElement * currElem) {}

// int window_backend = TreeIOFactory::add<visual::WindowBackend>(saveWindowBackend, loadWindowBackend);

}
