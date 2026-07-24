#include <assist/core/model/Base.h>
#include <assist/ast/AstFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/menu/GLRenderingMenu.h>
#include <assist/ast/binding/AST_Container.h>
#include <assist/ast/binding/AST_InternalDataContainer.h>

namespace assist::ast {

namespace TreeIO_GLRenderingFrame {

    bool save(gl::RenderingMenu * menu, AstElement * e) {
        TreeIO_ParamsContainer::save(menu,e);

        auto flag = e->addChild("VisualFlags");
        AstSaveFactory::invoke(&menu->getGLViewer()->getFrame()->getVisualFlags()->internalData(),flag);

        return true;
    }


    bool load(gl::RenderingMenu * menu, AstElement * e) {
        TreeIO_ParamsContainer::load(menu,e);

        for (auto child : e->childs()) {
            if (child->Value() == "VisualFlags") {
                AstLoadFactory::invoke(&menu->getGLViewer()->getFrame()->getVisualFlags()->internalData(),child);
            } else {
                std::cerr << "GLRenderingFrame cannot load " << child->Value() << std::endl;
            }
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        AstSaveFactory::add<gl::RenderingMenu>(&save);
        AstLoadFactory::add<gl::RenderingMenu>(&load);
    }

}

}
