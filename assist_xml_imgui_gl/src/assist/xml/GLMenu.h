#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/gl/GLMenu.h>
#include <assist/gl/menu/GLRenderingMenu.h>
#include <assist/xml/core/Container.h>

namespace assist::xml {

namespace XML_GLMenu {

    bool load(gl::GLMenu * m, TreeElement * parent) {
        XML_ParamsContainer::load(m,parent);

        for (auto it=parent->childs().cbegin();it!=parent->childs().cend();it++) {
            for (auto it2=m->getMenu().cbegin();it2!=m->getMenu().cend();it2++) {
                if (it2->second->className() == (*it)->Value()) {
                    xml::XMLLoadFactory::invoke(it2->second.get(),*it);
                }
            }
        }

        return false;
    }

    bool save(gl::GLMenu * menu, TreeElement * parent) {
        XML_ParamsContainer::save(menu,parent);

        for (auto it=menu->getMenu().cbegin();it!=menu->getMenu().cend();it++) {
            auto menu = parent->createChild(it->second->className());
            xml::XMLSaveFactory::invoke(it->second.get(),menu);
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLSaveFactory::add<gl::GLMenu>(&save);
        XMLLoadFactory::add<gl::GLMenu>(&load);
    }

}



namespace XML_BaseMenuGL {

    bool load(gl::BaseMenuGL * m, TreeElement * parent) {
        return false;
    }

    bool save(gl::BaseMenuGL * menu, TreeElement * parent) {

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLSaveFactory::add<gl::BaseMenuGL>(&save);
        XMLLoadFactory::add<gl::BaseMenuGL>(&load);
    }

}

}
