#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/OpenGlViewer.h>
#include <assist/xml/core/Container.h>

namespace assist::xml {

namespace XML_OpenGlViewer {

    bool save(gl::OpenGlViewer * gl, TreeElement * e) {
        XML_ParamsContainer::save(gl,e);

        auto frame = e->createChild("GLRenderingFrame");
        xml::XMLSaveFactory::invoke(gl->getFrame(),frame);

        auto menu = e->createChild("GLMenu");
        xml::XMLSaveFactory::invoke(gl->getMenu(),menu);

        if (gl->getFrame()->getCamera()) {
            if (gl->isDynamicCamera()) e->setAttribute("camera_dynamic",gl->getFrame()->getCamera()->getClassName());
            else e->setAttribute("camera_model",gl->getFrame()->getCamera()->getName());
        }

        if (gl->getFrame()->getInteraction()) {
            if (gl->isDynamicInteraction()) e->setAttribute("interaction_dynamic",gl->getFrame()->getInteraction()->getClassName());
            else e->setAttribute("interaction_model",gl->getFrame()->getInteraction()->getName());
        }


        return true;
    }

    bool load(gl::OpenGlViewer * gl, TreeElement * parent) {
        for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
            if ((*it)->Value() == "camera_dynamic") {
                auto c = gl::CameraFactory::create((*it)->get());
                if (c) gl->setDynamicCamera(c);
                else std::cerr << "Cannot create dynamic camera with type " << (*it)->get() << std::endl;
            } else if ((*it)->Value() == "camera_model") {
                gl::BaseCamera::SPtr c = std::dynamic_pointer_cast<gl::BaseCamera>(core::Context::getRootContext()->getNode((*it)->get()));
                if (c) gl->setModelCamera(c.get());
                else std::cerr << "Cannot find camera " << (*it)->get() << " in the model" << std::endl;
            } else if ((*it)->Value() == "interaction_dynamic") {
                auto i = gl::InteractionFactory::create((*it)->get());
                if (i) gl->setDynamicInteraction(i);
                else std::cerr << "Cannot create dynamic interaction with type " << (*it)->get() << std::endl;
            } else if ((*it)->Value() == "interaction_model") {
                gl::BaseInteraction::SPtr i = std::dynamic_pointer_cast<gl::BaseInteraction>(core::Context::getRootContext()->getNode((*it)->get()));
                if (i) gl->setModelInteraction(i.get());
                else std::cerr << "Cannot find camera " << (*it)->get() << " in the model" << std::endl;
            } else if (auto p = gl->getParam((*it)->Value())) {
                xml::XMLLoadFactory::invoke(p,parent);
            } else {
                std::cerr << "OpenGlViewer has no attribute " << (*it)->Value() << std::endl;
            }
        }

        for (unsigned i=0;i<parent->childs().size();i++) {
           auto xml = parent->childs()[i];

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
