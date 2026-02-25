#pragma once

#include <memory>
#include <assist/core/model/Context.h>
#include <assist/visual/window/WindowBackend.h>
#include <assist/visual/widget/WidgetData.h>

#include <assist/visual/window/MainWindow.h>
#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml {

namespace XML_Backend {

    void loadBackendFromXML(assist::visual::Backend * mw,TreeElement * currXmlElem) {
    //    XMLInternalDataLoading::SPtr loader(new XMLInternalDataLoading(currXmlElem));
    //    loader->initFromXML(mw->getBackend(),typeid(*mw->getBackend()));
    //    mw->setInternalDataLoading(loader);

        for (auto c : currXmlElem->childs()) {
            if (c->Value() == mw->getBackend()->getClassName()) {
                xml::XMLLoadFactory::invoke(mw->getBackend(),c);
            }
        }

    }

    bool load(assist::visual::Backend * mw, TreeElement * currXmlElem) {
        if (currXmlElem == NULL) return false;
        loadBackendFromXML(mw,currXmlElem);

        return true;
    }

    bool save(assist::visual::Backend * backend, TreeElement * currXmlElem) {
        for (auto itd=backend->getParams().cbegin();itd!=backend->getParams().cend();itd++) {
            auto d = (*itd);
            currXmlElem->writeAttribute(d->getName(), d->getValueString());
        }

        xml::XMLSaveFactory::invoke(backend->getBackend(),currXmlElem);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void)
    {
        xml::XMLLoadFactory::add<visual::Backend>(&load);
        xml::XMLSaveFactory::add<visual::Backend>(&save);
    }

}

// void loadWindowBackend(assist::visual::WindowBackend * mw, TreeElement * currXmlElem) {}

// void saveWindowBackend(assist::visual::WindowBackend * backend, TreeElement * currXmlElem) {}

// int window_backend = xml::XMLFactory::add<visual::WindowBackend>(saveWindowBackend, loadWindowBackend);

}
