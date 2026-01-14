#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/GLRenderingFrame.h>
#include <assist/xml/core/Container.h>

namespace assist::xml {

//namespace XML_VisualFlags {

//    bool save(gl::VisualFlags * frame, TreeElement * e) {
//        for (auto it = frame->cbegin();it!=frame->cend();it++) {
//            auto c = e->createChild(it->second->getClassName());
//            xml::XMLSaveFactory::invoke(it->second.get(),c);
//        }

//        return true;
//    }


//    bool load(gl::VisualFlags * gl, TreeElement * parent) {
//        for (auto it=parent->childs().cbegin();it!=parent->childs().cend();it++) {
//            for (auto it2=gl->getFlags().cbegin();it2!=gl->getFlags().cend();it2++) {
//                if (it2->second->getName() == (*it)->Value()) {
//                    xml::XMLLoadFactory::invoke(it2->second.get(),*it);
//                }
//            }
//        }

//        return true;
//    }

//    static void initPlugin(void) __attribute__((constructor));
//    static void initPlugin(void) {
//        XMLSaveFactory::add<gl::VisualFlags>(&save);
//        XMLLoadFactory::add<gl::VisualFlags>(&load);
//    }

//}



namespace XML_DisplayFlag {

    bool save(gl::DisplayFlag * c, TreeElement * parent) {
        return XML_ParamsContainer::save(c,parent);
    }

    bool load(gl::DisplayFlag * c, TreeElement * parent) {
        return XML_ParamsContainer::load(c,parent);
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLSaveFactory::add<gl::DisplayFlag>(&save);
        XMLLoadFactory::add<gl::DisplayFlag>(&load);
    }

}

}
