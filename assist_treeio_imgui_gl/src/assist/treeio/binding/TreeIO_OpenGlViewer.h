#pragma once

#include <assist/core/model/Base.h>
#include <assist/ast/AstFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/OpenGlViewer.h>
#include <assist/ast/binding/AST_Container.h>

namespace assist::ast {

namespace TreeIO_OpenGlViewer {

    bool save(gl::OpenGlViewer * gl, AstElement * e) {
        TreeIO_ParamsContainer::save(gl,e);

        auto frame = e->addChild("GLRenderingFrame");
        AstSaveFactory::invoke(gl->getFrame(),frame);

        auto menu = e->addChild("GLMenu");
        AstSaveFactory::invoke(gl->getMenu(),menu);

        return true;
    }

    bool load(gl::OpenGlViewer * gl, AstElement * parent) {
        for (auto attr : parent->attributes()) {
            if (auto p = gl->getParam(attr->Value())) {
                AstLoadFactory::invoke(p,parent);
            } else {
                std::cerr << "OpenGlViewer has no attribute " << attr->Value() << std::endl;
            }
        }

        for (auto child : parent->childs()) {
           if (child->Value() == "GLRenderingFrame") {
               AstLoadFactory::invoke(gl->getFrame(),child);
           } else if (child->Value() == "GLMenu") {
               AstLoadFactory::invoke(gl->getMenu(),child);
           } else {
               std::cerr << "OpenGlViewer cannot load child " << child->Value() << std::endl;
           }
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        AstSaveFactory::add<gl::OpenGlViewer>(&save);
        AstLoadFactory::add<gl::OpenGlViewer>(&load);
    }

}

}
