#pragma once

#include <map>
#include <vector>
#include <memory>
#include <assist/core/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/vector.h>
#include <assist/core/helper/Cast.h>
#include <assist/visual/widget/WidgetData.h>

namespace assist::visual {

class MenuDrawer {
public:
    typedef std::shared_ptr<MenuDrawer> SPtr;

    virtual bool accept(core::BaseNode::SPtr node) = 0;

    virtual const char * getName() = 0;

    virtual BaseWidgetData::SPtr draw_tree(core::BaseNode::SPtr node) = 0;
};

class MenuNodeFactory {
public:

    static BaseWidgetData::SPtr draw_as_tree(core::BaseNode::WPtr node_wptr) {
        auto n = node_wptr.lock();
        if (!n) return NULL;

        for(auto it=getInstance()->m_menu_drawer.cbegin();it!=getInstance()->m_menu_drawer.cend();it++) {
            if (! (*it)->accept(n)) continue;

            if (auto w = (*it)->draw_tree(n)) return w;
        }

        return NULL;
    }

    static MenuNodeFactory * getInstance();

    class MenuNodeCreator {
    public:

        MenuNodeCreator() {}

        template<class DRAWER>
        MenuNodeCreator & add_menu() {
            MenuNodeFactory::getInstance()->m_menu_drawer.insert(MenuDrawer::SPtr(new DRAWER()));
            return *this;
        }

        operator int() { return 0; }
    };

//    template<class DRAWER>
//    static int add_menu() {
//        getInstance()->m_menu_drawer.insert(MenuDrawer::SPtr(new DRAWER()));
//        return 0;
//    }

private:
    std::set<MenuDrawer::SPtr > m_menu_drawer;

};

}
