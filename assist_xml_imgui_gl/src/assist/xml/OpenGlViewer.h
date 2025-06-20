#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/OpenGlViewer.h>
#include <assist/xml/core/ParamsContainer.h>

namespace assist::xml {

bool save(gl::OpenGlViewer * gl, TreeElement::SPtr e) {
    save((core::ParamsContainer*)gl,e);

    auto frame = TreeElement::create("GLRenderingFrame");
    xml::XMLFactory::save(gl->getFrame(),frame);
    e->insertEndChild(frame);

    auto menu = TreeElement::create("GLMenu");
    xml::XMLFactory::save(gl->getMenu(),menu);
    e->insertEndChild(menu);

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

bool load(gl::OpenGlViewer * gl, TreeElement::SPtr parent) {
    for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
        if (it->first == "camera_dynamic") {
            auto c = gl::CameraFactory::create(it->second);
            if (c) gl->setDynamicCamera(c);
            else std::cerr << "Cannot create dynamic camera with type " << it->second << std::endl;
        } else if (it->first == "camera_model") {
            gl::BaseCamera::SPtr c = std::dynamic_pointer_cast<gl::BaseCamera>(core::Context::getRootContext()->getNode(it->second).lock());
            if (c) gl->setModelCamera(c.get());
            else std::cerr << "Cannot find camera " << it->second << " in the model" << std::endl;
        } else if (it->first == "interaction_dynamic") {
            auto i = gl::InteractionFactory::create(it->second);
            if (i) gl->setDynamicInteraction(i);
            else std::cerr << "Cannot create dynamic interaction with type " << it->second << std::endl;
        } else if (it->first == "interaction_model") {
            gl::BaseInteraction::SPtr i = std::dynamic_pointer_cast<gl::BaseInteraction>(core::Context::getRootContext()->getNode(it->second).lock());
            if (i) gl->setModelInteraction(i.get());
            else std::cerr << "Cannot find camera " << it->second << " in the model" << std::endl;
        } else if (auto p = gl->getParam(it->first).lock()) {
            xml::XMLFactory::load(p,parent);
        } else {
            std::cerr << "OpenGlViewer has no attribute " << it->first << std::endl;
        }
    }

    for (unsigned i=0;i<parent->childs().size();i++) {
       auto xml = parent->childs()[i];

       if (xml->Value() == "GLRenderingFrame") {
           xml::XMLFactory::load(gl->getFrame(),xml);
       } else if (xml->Value() == "GLMenu") {
           xml::XMLFactory::load(gl->getMenu(),xml);
       } else {
           std::cerr << "OpenGlViewer cannot load child " << xml->Value() << std::endl;
       }
    }

    return true;
}

}
