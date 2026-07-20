#pragma once

#include <assist/core/model/Base.h>
#include <assist/treeio/TreeIOFactory.h>
#include <assist/gl/GLMenu.h>
#include <assist/gl/menu/GLRenderingMenu.h>
#include <assist/treeio/binding/TreeIO_Container.h>

namespace assist::treeio {

namespace TreeIO_GLMenu {

    bool load(gl::GLMenu * m, TreeElement * parent) {
        TreeIO_ParamsContainer::load(m,parent);

        for (auto c : parent->childs()) {
            for (auto it2=m->getMenu().cbegin();it2!=m->getMenu().cend();it2++) {
                if (it2->second->className() == c->Value()) {
                    TreeIOLoadFactory::invoke(it2->second.get(),c);
                }
            }
        }

        return false;
    }

    bool save(gl::GLMenu * menu, TreeElement * parent) {
        TreeIO_ParamsContainer::save(menu,parent);

        for (auto it=menu->getMenu().cbegin();it!=menu->getMenu().cend();it++) {
            auto menu = parent->addChild(it->second->className());
            TreeIOSaveFactory::invoke(it->second.get(),menu);
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOSaveFactory::add<gl::GLMenu>(&save);
        TreeIOLoadFactory::add<gl::GLMenu>(&load);
    }

}



//namespace TreeIO_BaseMenuGL {

//    bool load(gl::BaseMenuGL * m, TreeElement * parent) {
//        return false;
//    }

//    bool save(gl::BaseMenuGL * menu, TreeElement * parent) {

//        return true;
//    }

//    static void initPlugin(void) __attribute__((constructor));
//    static void initPlugin(void) {
//        TreeIOSaveFactory::add<gl::BaseMenuGL>(&save);
//        TreeIOLoadFactory::add<gl::BaseMenuGL>(&load);
//    }

//}

}
