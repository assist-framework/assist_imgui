#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/menu/GLRenderingMenu.h>
#include <assist/xml/XML_Container.h>
#include <assist/xml/XML_InternalDataContainer.h>

namespace assist::xml {

namespace XML_GLRenderingFrame {

    bool save(gl::RenderingMenu * menu, TreeElement * e) {
        XML_ParamsContainer::save(menu,e);

        auto flag = e->addChild("VisualFlags");
        xml::XMLSaveFactory::invoke(&menu->getGLViewer()->getFrame()->getVisualFlags()->internalData(),flag);

        return true;
    }


    bool load(gl::RenderingMenu * menu, TreeElement * e) {
        XML_ParamsContainer::load(menu,e);

        for (auto xml : e->childs()) {
            if (xml->Value() == "VisualFlags") {
                xml::XMLLoadFactory::invoke(&menu->getGLViewer()->getFrame()->getVisualFlags()->internalData(),xml);
            } else {
                std::cerr << "GLRenderingFrame cannot load " << xml->Value() << std::endl;
            }
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLSaveFactory::add<gl::RenderingMenu>(&save);
        XMLLoadFactory::add<gl::RenderingMenu>(&load);
    }

}

}
