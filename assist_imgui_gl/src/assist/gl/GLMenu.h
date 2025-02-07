#pragma once

#include <memory>
#include <map>
#include <functional>
#include <assist/core/model/Base.h>
#include <assist/core/model/links/DataLinks.h>

namespace assist::gl {

class GLRenderingFrame;
class GLMenu;

class BaseMenuGL {
    friend class GLMenu;
public:
    typedef std::shared_ptr<BaseMenuGL> SPtr;

    //during menu draw
    virtual void draw_menu() = 0;

    virtual const char * name() const = 0;

    virtual void init() {}

    virtual void pre_draw_gl( ) {}

    virtual void post_draw_gl() {}

    virtual std::string className() const { return core::helper::NameDecoder::decodeClassName(typeid(*this)); }

    virtual void loadFromXml(core::helper::TreeElement::SPtr ) {}

    virtual void saveToXml(core::helper::TreeElement::SPtr ) {}

    GLRenderingFrame * getGLRenderingFrame();

protected:
    GLMenu * m_menu;
};

class GLMenu {
public:

    GLMenu(GLRenderingFrame * f);

    void loadFromXml(core::helper::TreeElement::SPtr menu) {
        m_shareLoad = menu;
//        for (auto itm=m_menu.cbegin();itm!=m_menu.cend();itm++) {
//            initFromXml(itm->second.get());
//        }
        for (unsigned i=0;i<menu->childs().size();i++) {
            if (menu->childs()[i]->Value() == "GLMenu") {
                menu->childs()[i]->getAttribute("width",m_menuWidth);
                menu->removeChild(menu->childs()[i]);
                break;
            }
        }
    }

    virtual void saveToXml(core::helper::TreeElement::SPtr menu) {
//        for (auto it=m_menu.cbegin();it!=m_menu.cend();it++) {
//            core::helper::TreeElement::SPtr component = core::helper::TreeElement::create(it->second->getClassName());

//            for (auto itd=it->second->getParams().cbegin();itd!=it->second->getParams().cend();itd++) {
//                auto d = (*itd);
//                component->setAttribute(d->getName(), d->getValueString());
//            }

//            it->second->saveToXml(component);

//            if (component->childs().size() || component->attributes().size())
//                currXmlElem->insertEndChild(component);
//        }

        core::helper::TreeElement::SPtr submenu = core::helper::TreeElement::create("GLMenu");
        submenu->setAttribute("width",m_menuWidth);
        menu->insertEndChild(submenu);

        for (auto it=m_menu.cbegin();it!=m_menu.cend();it++) {
            core::helper::TreeElement::SPtr submenu = core::helper::TreeElement::create(it->second->className());

            it->second->saveToXml(menu);

            if (submenu->childs().size() || submenu->attributes().size())
                menu->insertEndChild(submenu);
        }
    }

    void draw_menu();

    void pre_draw_gl();

    void post_draw_gl();

    template<class T>
    static inline int addMenu(int id = typeid(T).hash_code()) {
        return addMenu(id,[](){ return BaseMenuGL::SPtr(new T()); });
    }

    inline GLRenderingFrame * getGLRenderingFrame() { return m_frame; }

private:
    float m_menuWidth, m_rightPaneWidth;
    std::map<size_t,BaseMenuGL::SPtr> m_menu;
    core::helper::TreeElement::SPtr m_shareLoad;
    GLRenderingFrame * m_frame;

    void ShowMenu();

    static int addMenu(size_t id, std::function<BaseMenuGL::SPtr()> f);

    void initFromXml(BaseMenuGL * menu) {
        if (m_shareLoad == NULL) return;

        for (auto it = m_shareLoad->childs().cbegin();it!=m_shareLoad->childs().cend();it++) {
            if ((*it)->Value() == menu->className()) {
//                for (auto ita=(*it)->attributes().cbegin(); ita!=(*it)->attributes().cend(); ita++) {
//                    menu->setAttribute(ita->first, ita->second);
//                }

                menu->loadFromXml(*it);

                m_shareLoad->removeChild(*it);
                return;
            }
        }
    }
};

}
