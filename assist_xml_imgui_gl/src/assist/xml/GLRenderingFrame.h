#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/GLRenderingFrame.h>
#include <assist/xml/core/Container.h>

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
            } else {
                std::cerr << "GLRenderingFrame cannot load " << xml->Value() << std::endl;
            }
        }

        //            bool dynamic;
        //            xml->getAttribute("dynamic",dynamic);

        //            if (dynamic) {
        //                std::string className;
        //                xml->getAttribute("className",className);
        //                m_local_camera = CameraFactory::create(className);
        //                m_camera = m_local_camera.get();
        //            } else {
        //                size_t id;
        //                xml->getAttribute("id",id);

        //                for (auto it = GLContext::getGlContext()->getAvailCamera().cbegin();it!=GLContext::getGlContext()->getAvailCamera().cend(); it++) {
        //                    if ((*it)->getCameraId() == id) {
        //                        m_camera = (*it);
        //                    }
        //                }
        //            }

        //            if (m_camera == NULL) {
        //                std::cerr << "Cannot load or create camera" << std::endl;
        //                return;
        //            }

        //            auto params=m_camera->getCameraParams();
        //            for (unsigned i=0;i<params->size();i++) {
        //                auto param = params->get(i);
        //                if (! xml->Attribute(param->getName())) continue;

        //                std::string p;
        //                xml->getAttribute(param->getName(),p);
        //                param->setValueString(p.c_str());
        //            }
        //        } else if (xml->Value() == "Interaction") {
        //            bool dynamic;
        //            xml->getAttribute("dynamic",dynamic);

        //            if (dynamic) {
        //                std::string className;
        //                xml->getAttribute("className",className);
        //                m_local_interaction = InteractionFactory::create(className);
        //                m_interaction = m_local_interaction.get();
        //            } else {
        //                size_t id;
        //                xml->getAttribute("id",id);

        //                for (auto it = GLContext::getGlContext()->getAvailInteraction().cbegin();it!=GLContext::getGlContext()->getAvailInteraction().cend(); it++) {
        //                    if ((*it)->getInteractionId() == id) {
        //                        m_interaction = (*it);
        //                    }
        //                }
        //            }

        //            if (m_interaction == NULL) {
        //                std::cerr << "Cannot load or create interaction" << std::endl;
        //                return;
        //            }

        //            for (auto it=m_interaction->getInteractionParams().cbegin();it!=m_interaction->getInteractionParams().cend();it++) {
        //                if (! xml->Attribute((*it)->getName())) continue;

        //                std::string p;
        //                xml->getAttribute((*it)->getName(),p);
        //                (*it)->setValueString(p.c_str());
        //            }
        //        }
        // }

        // if (gl->getCamera())
        //     gl->getCamera()->resetCamera();

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLSaveFactory::add<gl::GLRenderingFrame>(&save);
        XMLLoadFactory::add<gl::GLRenderingFrame>(&load);
    }

}

}
