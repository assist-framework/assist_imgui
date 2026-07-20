#pragma once

#include <assist/core/model/Base.h>
#include <assist/treeio/TreeIOFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/OpenGlViewer.h>
#include <assist/treeio/binding/TreeIO_Container.h>

namespace assist::treeio {

namespace TreeIO_OpenGlViewer {

    bool save(gl::OpenGlViewer * gl, TreeElement * e) {
        TreeIO_ParamsContainer::save(gl,e);

        auto frame = e->addChild("GLRenderingFrame");
        TreeIOSaveFactory::invoke(gl->getFrame(),frame);

        auto menu = e->addChild("GLMenu");
        TreeIOSaveFactory::invoke(gl->getMenu(),menu);

        return true;
    }

    bool load(gl::OpenGlViewer * gl, TreeElement * parent) {
        for (auto attr : parent->attributes()) {
            if (auto p = gl->getParam(attr->Value())) {
                TreeIOLoadFactory::invoke(p,parent);
            } else {
                std::cerr << "OpenGlViewer has no attribute " << attr->Value() << std::endl;
            }
        }

        for (auto child : parent->childs()) {
           if (child->Value() == "GLRenderingFrame") {
               TreeIOLoadFactory::invoke(gl->getFrame(),child);
           } else if (child->Value() == "GLMenu") {
               TreeIOLoadFactory::invoke(gl->getMenu(),child);
           } else {
               std::cerr << "OpenGlViewer cannot load child " << child->Value() << std::endl;
           }
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOSaveFactory::add<gl::OpenGlViewer>(&save);
        TreeIOLoadFactory::add<gl::OpenGlViewer>(&load);
    }

}

}
