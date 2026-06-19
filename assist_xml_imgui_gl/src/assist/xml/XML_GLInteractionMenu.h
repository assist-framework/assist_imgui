#pragma once

#include <assist/xml/XMLFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/menu/GLInteractionMenu.h>
#include <assist/xml/XML_Container.h>
#include <assist/xml/XML_InternalDataContainer.h>

namespace assist::xml {
 
 namespace XML_GLInteractionMenu {

     void read_camera(gl::OpenGlViewer * viewer, TreeElement * e) {
         auto local_camera = gl::CameraFactory::create(e->Value());
         if (local_camera) xml::XMLLoadFactory::invoke(local_camera,e);
         local_camera->set_need_init(false);
         viewer->setDynamicCamera(local_camera);
     }

     void read_interaction(gl::OpenGlViewer * viewer, TreeElement * e) {
         auto local_camera = gl::InteractionFactory::create(e->Value());
         if (local_camera) xml::XMLLoadFactory::invoke(local_camera,e);

         viewer->setDynamicInteraction(local_camera);
     }

     bool load(gl::GLInteractionMenu * menu, TreeElement * e) {
         XML_ParamsContainer::load(menu,e);

         for (auto xml : e->childs()) {
             if (xml->Value() == "Camera") {
                 for (auto c : xml->childs()) {
                    read_camera(menu->getGLViewer(),c);
                 }
             } else if (xml->Value() == "Interaction") {
                 for (auto c : xml->childs()) {
                    read_interaction(menu->getGLViewer(),c);
                 }
             } else {
                 std::cerr << "GLRenderingFrame cannot load " << xml->Value() << std::endl;
             }
         }

         return true;
     }

     bool save(gl::GLInteractionMenu * menu,  TreeElement * e) {
         if (menu->getGLViewer()->getFrame()->getCamera()) {
             auto c = e->addChild("Camera");

             auto camera = menu->getGLViewer()->getFrame()->getCamera();
             auto c_xml = c->addChild(core::helper::NameDecoder::decodeClassName(typeid(*camera)));

             xml::XMLSaveFactory::invoke(camera,c_xml);
         }

         if (menu->getGLViewer()->getFrame()->getInteraction()) {
             auto c = e->addChild("Interaction");

             auto interaction = menu->getGLViewer()->getFrame()->getInteraction();
             auto i_xml = c->addChild(core::helper::NameDecoder::decodeClassName(typeid(*interaction)));

             xml::XMLSaveFactory::invoke(interaction,i_xml);
         }



         return true;
     }

     static void initPlugin(void) __attribute__((constructor));
     static void initPlugin(void) {
         XMLSaveFactory::add<gl::GLInteractionMenu>(&save);
         XMLLoadFactory::add<gl::GLInteractionMenu>(&load);
     }

 }
    
}
