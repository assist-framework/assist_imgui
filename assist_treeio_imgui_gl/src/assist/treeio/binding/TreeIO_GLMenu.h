#pragma once

#include <assist/core/model/Base.h>
#include <assist/ast/AstFactory.h>
#include <assist/gl/GLMenu.h>
#include <assist/gl/menu/GLRenderingMenu.h>
#include <assist/ast/binding/AST_Container.h>

namespace assist::ast {

namespace TreeIO_GLMenu {

    bool load(gl::GLMenu * m, AstElement * parent) {
        TreeIO_ParamsContainer::load(m,parent);

        for (auto c : parent->childs()) {
            for (auto it2=m->getMenu().cbegin();it2!=m->getMenu().cend();it2++) {
                if (it2->second->className() == c->Value()) {
                    AstLoadFactory::invoke(it2->second.get(),c);
                }
            }
        }

        return false;
    }

    bool save(gl::GLMenu * menu, AstElement * parent) {
        TreeIO_ParamsContainer::save(menu,parent);

        for (auto it=menu->getMenu().cbegin();it!=menu->getMenu().cend();it++) {
            auto menu = parent->addChild(it->second->className());
            AstSaveFactory::invoke(it->second.get(),menu);
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        AstSaveFactory::add<gl::GLMenu>(&save);
        AstLoadFactory::add<gl::GLMenu>(&load);
    }

}



//namespace TreeIO_BaseMenuGL {

//    bool load(gl::BaseMenuGL * m, AstElement * parent) {
//        return false;
//    }

//    bool save(gl::BaseMenuGL * menu, AstElement * parent) {

//        return true;
//    }

//    static void initPlugin(void) __attribute__((constructor));
//    static void initPlugin(void) {
//        AstSaveFactory::add<gl::BaseMenuGL>(&save);
//        AstLoadFactory::add<gl::BaseMenuGL>(&load);
//    }

//}

}
