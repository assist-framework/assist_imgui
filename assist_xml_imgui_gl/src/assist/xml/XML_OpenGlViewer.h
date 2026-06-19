#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/OpenGlViewer.h>
#include <assist/xml/XML_Container.h>

namespace assist::xml {

namespace XML_OpenGlViewer {

    bool save(gl::OpenGlViewer * gl, TreeElement * e) {
        XML_ParamsContainer::save(gl,e);

        auto frame = e->addChild("GLRenderingFrame");
        xml::XMLSaveFactory::invoke(gl->getFrame(),frame);

        auto menu = e->addChild("GLMenu");
        xml::XMLSaveFactory::invoke(gl->getMenu(),menu);

        return true;
    }

    bool load(gl::OpenGlViewer * gl, TreeElement * parent) {
        for (auto attr : parent->attributes()) {
            if (auto p = gl->getParam(attr->Value())) {
                xml::XMLLoadFactory::invoke(p,parent);
            } else {
                std::cerr << "OpenGlViewer has no attribute " << attr->Value() << std::endl;
            }
        }

        for (auto xml : parent->childs()) {
           if (xml->Value() == "GLRenderingFrame") {
               xml::XMLLoadFactory::invoke(gl->getFrame(),xml);
           } else if (xml->Value() == "GLMenu") {
               xml::XMLLoadFactory::invoke(gl->getMenu(),xml);
           } else {
               std::cerr << "OpenGlViewer cannot load child " << xml->Value() << std::endl;
           }
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLSaveFactory::add<gl::OpenGlViewer>(&save);
        XMLLoadFactory::add<gl::OpenGlViewer>(&load);
    }

}

}
