#include <assist/core/model/Base.h>
#include <assist/treeio/TreeIOFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/menu/GLRenderingMenu.h>
#include <assist/treeio/binding/TreeIO_Container.h>
#include <assist/treeio/binding/TreeIO_InternalDataContainer.h>

namespace assist::treeio {

namespace TreeIO_GLRenderingFrame {

    bool save(gl::RenderingMenu * menu, TreeElement * e) {
        TreeIO_ParamsContainer::save(menu,e);

        auto flag = e->addChild("VisualFlags");
        TreeIOSaveFactory::invoke(&menu->getGLViewer()->getFrame()->getVisualFlags()->internalData(),flag);

        return true;
    }


    bool load(gl::RenderingMenu * menu, TreeElement * e) {
        TreeIO_ParamsContainer::load(menu,e);

        for (auto child : e->childs()) {
            if (child->Value() == "VisualFlags") {
                TreeIOLoadFactory::invoke(&menu->getGLViewer()->getFrame()->getVisualFlags()->internalData(),child);
            } else {
                std::cerr << "GLRenderingFrame cannot load " << child->Value() << std::endl;
            }
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOSaveFactory::add<gl::RenderingMenu>(&save);
        TreeIOLoadFactory::add<gl::RenderingMenu>(&load);
    }

}

}
