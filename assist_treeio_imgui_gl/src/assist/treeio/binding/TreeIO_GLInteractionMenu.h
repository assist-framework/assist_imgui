#pragma once

#include <assist/ast/AstFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/menu/GLInteractionMenu.h>
#include <assist/ast/binding/AST_Container.h>
#include <assist/ast/binding/AST_InternalDataContainer.h>

namespace assist::ast {

namespace TreeIO_GLInteractionMenu {

void read_camera(gl::OpenGlViewer * viewer, AstElement * e) {
    auto local_camera = gl::CameraFactory::create(e->Value());
    if (local_camera) AstLoadFactory::invoke(local_camera,e);
    viewer->setDynamicCamera(local_camera);
}

void read_interaction(gl::OpenGlViewer * viewer, AstElement * e) {
    auto local_camera = gl::InteractionFactory::create(e->Value());
    if (local_camera) AstLoadFactory::invoke(local_camera,e);

    viewer->setDynamicInteraction(local_camera);
}

bool load(gl::GLInteractionMenu * menu, AstElement * e) {
    TreeIO_ParamsContainer::load(menu,e);

    for (auto child : e->childs()) {
        if (child->Value() == "Camera") {
            for (auto c : child->childs()) {
                read_camera(menu->getGLViewer(),c);
            }
        } else if (child->Value() == "Interaction") {
            for (auto c : child->childs()) {
                read_interaction(menu->getGLViewer(),c);
            }
        } else {
            std::cerr << "GLRenderingFrame cannot load " << child->Value() << std::endl;
        }
    }

    return true;
}

bool save(gl::GLInteractionMenu * menu,  AstElement * e) {
    if (menu->getGLViewer()->getFrame()->getCamera()) {
        auto c = e->addChild("Camera");

        auto camera = menu->getGLViewer()->getFrame()->getCamera();
        auto c_child = c->addChild(core::helper::NameDecoder::decodeClassName(typeid(*camera)));

        AstSaveFactory::invoke(camera,c_child);
    }

    if (menu->getGLViewer()->getFrame()->getInteraction()) {
        auto c = e->addChild("Interaction");

        auto interaction = menu->getGLViewer()->getFrame()->getInteraction();
        auto i_child = c->addChild(core::helper::NameDecoder::decodeClassName(typeid(*interaction)));

        AstSaveFactory::invoke(interaction,i_child);
    }



    return true;
}

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    AstSaveFactory::add<gl::GLInteractionMenu>(&save);
    AstLoadFactory::add<gl::GLInteractionMenu>(&load);
}

}

}
