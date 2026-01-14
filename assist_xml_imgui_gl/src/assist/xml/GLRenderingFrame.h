#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/GLRenderingFrame.h>
#include <assist/xml/core/Container.h>
#include <assist/xml/core/InternalDataContainer.h>

namespace assist::xml {

namespace XML_GLRenderingFrame {

    bool save(gl::GLRenderingFrame * frame, TreeElement * e) {
        XML_ParamsContainer::save(frame,e);

        if (frame->getCamera()) {
            auto c = e->createChild("Camera");
            xml::XMLSaveFactory::invoke(frame->getCamera(),c);
        }

        if (frame->getInteraction()) {
            auto c = e->createChild("Interaction");
            xml::XMLSaveFactory::invoke(frame->getInteraction(),c);
        }

        auto flag = e->createChild("VisualFlags");
        xml::XMLSaveFactory::invoke(&frame->getVisualFlags()->internalData(),flag);

        return true;
    }


    bool load(gl::GLRenderingFrame * gl, TreeElement * e) {
        XML_ParamsContainer::load(gl,e);

        for (unsigned i=0;i<e->childs().size();i++) {
            auto xml = e->childs()[i];

            if (xml->Value() == "Camera") {
                if (gl->getCamera()) xml::XMLLoadFactory::invoke(gl->getCamera(),xml);
                else std::cerr << "GLRenderingFrame try to load a camera but no camera is set" << std::endl;
            } else if (xml->Value() == "Interaction") {
                if (gl->getInteraction()) xml::XMLLoadFactory::invoke(gl->getInteraction(),xml);
                else std::cerr << "GLRenderingFrame try to load an interaction but no camera is set" << std::endl;
            } else if (xml->Value() == "VisualFlags") {
                xml::XMLLoadFactory::invoke(&gl->getVisualFlags()->internalData(),xml);
            } else {
                std::cerr << "GLRenderingFrame cannot load " << xml->Value() << std::endl;
            }
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLSaveFactory::add<gl::GLRenderingFrame>(&save);
        XMLLoadFactory::add<gl::GLRenderingFrame>(&load);
    }

}

}
