#include <assist/core/model/Base.h>
#include <assist/treeio/TreeIOFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/GLRenderingFrame.h>
#include <assist/treeio/binding/TreeIO_Container.h>

namespace assist::treeio {

//namespace TreeIO_VisualFlags {

//    bool save(gl::VisualFlags * frame, TreeElement * e) {
//        for (auto it = frame->cbegin();it!=frame->cend();it++) {
//            auto c = e->createChild(it->second->getClassName());
//            TreeIOSaveFactory::invoke(it->second.get(),c);
//        }

//        return true;
//    }


//    bool load(gl::VisualFlags * gl, TreeElement * parent) {
//        for (auto it=parent->childs().cbegin();it!=parent->childs().cend();it++) {
//            for (auto it2=gl->getFlags().cbegin();it2!=gl->getFlags().cend();it2++) {
//                if (it2->second->getName() == (*it)->Value()) {
//                    TreeIOLoadFactory::invoke(it2->second.get(),*it);
//                }
//            }
//        }

//        return true;
//    }

//    static void initPlugin(void) __attribute__((constructor));
//    static void initPlugin(void) {
//        TreeIOSaveFactory::add<gl::VisualFlags>(&save);
//        TreeIOLoadFactory::add<gl::VisualFlags>(&load);
//    }

//}



namespace TreeIO_DisplayFlag {

    bool save(gl::DisplayFlag * c, TreeElement * parent) {
        return TreeIO_ParamsContainer::save(c,parent);
    }

    bool load(gl::DisplayFlag * c, TreeElement * parent) {
        return TreeIO_ParamsContainer::load(c,parent);
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOSaveFactory::add<gl::DisplayFlag>(&save);
        TreeIOLoadFactory::add<gl::DisplayFlag>(&load);
    }

}

}
