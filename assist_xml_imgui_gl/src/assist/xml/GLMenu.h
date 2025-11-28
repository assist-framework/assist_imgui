#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/gl/GLMenu.h>

namespace assist::xml {

namespace XML_GLMenu {

    //    core::helper::TreeElement::SPtr m_shareLoad;


    //    void initFromXml(BaseMenuGL * menu) {
    //        if (m_shareLoad == NULL) return;

    //        for (auto it = m_shareLoad->childs().cbegin();it!=m_shareLoad->childs().cend();it++) {
    //            if ((*it)->Value() == menu->className()) {
    ////                for (auto ita=(*it)->attributes().cbegin(); ita!=(*it)->attributes().cend(); ita++) {
    ////                    menu->setAttribute(ita->first, ita->second);
    ////                }

    //                menu->loadFromXml(*it);

    //                m_shareLoad->removeChild(*it);
    //                return;
    //            }
    //        }
    //    }

    bool load(gl::GLMenu * , TreeElement *) {

        return true;
    }

    bool save(gl::GLMenu * , TreeElement * /*parent*/) {
        // auto menu = TreeElement::create("Menu");
        // for (auto it=m->getMenu().cbegin();it!=m->getMenu().cend();it++) {
        //     xml::XMLFactory::save(it->second.get(),menu);
        // }
        // if (menu->childs().size())
            // parent->insertEndChild(menu);

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLSaveFactory::add<gl::GLMenu>(&save);
        XMLLoadFactory::add<gl::GLMenu>(&load);
    }

}

}
