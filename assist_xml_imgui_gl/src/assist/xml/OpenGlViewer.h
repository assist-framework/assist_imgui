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

        if (gl->getFrame()->getCamera()) {
            if (gl->isDynamicCamera()) e->writeAttribute("camera_dynamic",gl->getFrame()->getCamera()->getClassName());
            else e->writeAttribute("camera_model",gl->getFrame()->getCamera()->getName());
        }

        if (gl->getFrame()->getInteraction()) {
            if (gl->isDynamicInteraction()) e->writeAttribute("interaction_dynamic",gl->getFrame()->getInteraction()->getClassName());
            else e->writeAttribute("interaction_model",gl->getFrame()->getInteraction()->getName());
        }


        return true;
    }

    bool load(gl::OpenGlViewer * gl, TreeElement * parent) {
        for (auto attr : parent->attributes()) {
            if (attr->Value() == "camera_dynamic") {
                auto c = gl::CameraFactory::create(attr->get());
                if (c) gl->setDynamicCamera(c);
                else std::cerr << "Cannot create dynamic camera with type " << attr->get() << std::endl;
            } else if (attr->Value() == "camera_model") {
                gl::BaseCamera::SPtr c = std::dynamic_pointer_cast<gl::BaseCamera>(core::Context::getRootContext()->getNode(attr->get()));
                if (c) gl->setModelCamera(c.get());
                else std::cerr << "Cannot find camera " << attr->get() << " in the model" << std::endl;
            } else if (attr->Value() == "interaction_dynamic") {
                auto i = gl::InteractionFactory::create(attr->get());
                if (i) gl->setDynamicInteraction(i);
                else std::cerr << "Cannot create dynamic interaction with type " << attr->get() << std::endl;
            } else if (attr->Value() == "interaction_model") {
                gl::BaseInteraction::SPtr i = std::dynamic_pointer_cast<gl::BaseInteraction>(core::Context::getRootContext()->getNode(attr->get()));
                if (i) gl->setModelInteraction(i.get());
                else std::cerr << "Cannot find camera " << attr->get() << " in the model" << std::endl;
            } else if (auto p = gl->getParam(attr->Value())) {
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
