#pragma once

#include <map>
#include <vector>
#include <memory>
#include <assist/core/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/vector.h>
#include <assist/core/helper/Cast.h>
#include <assist/visual/widget/WidgetData.h>
#include <assist/visual/ActionMenuNodeFactory.h>

namespace assist::visual {

class ActionMenuNodeDrawer {
public:
    typedef std::shared_ptr<ActionMenuNodeDrawer> SPtr;

    virtual bool accept(core::BaseNode::SPtr node) = 0;

    virtual BaseWidgetData::SPtr draw_tree(core::BaseNode::SPtr node) = 0;
};

class ActionMenuPinDrawer {
public:
    typedef std::shared_ptr<ActionMenuPinDrawer> SPtr;

    virtual bool accept(core::BaseConnectable::SPtr node) = 0;

    virtual BaseWidgetData::SPtr draw_tree(core::BaseConnectable::SPtr node) = 0;
};

class ActionMenuFactory {
public:

    static BaseWidgetData::SPtr draw_as_tree(core::BaseNode::WPtr node_wptr) {
        auto n = node_wptr.lock();
        if (!n) return NULL;

        for(auto it=getInstance()->m_menu_node_drawer.cbegin();it!=getInstance()->m_menu_node_drawer.cend();it++) {
            if (! (*it)->accept(n)) continue;

            if (auto w = (*it)->draw_tree(n)) return w;
        }

        return NULL;
    }

    static BaseWidgetData::SPtr draw_as_tree(core::BaseConnectable::WPtr pin_wptr) {
        auto n = pin_wptr.lock();
        if (!n) return NULL;

        for(auto it=getInstance()->m_menu_pin_drawer.cbegin();it!=getInstance()->m_menu_pin_drawer.cend();it++) {
            if (! (*it)->accept(n)) continue;

            if (auto w = (*it)->draw_tree(n)) return w;
        }

        return NULL;
    }

    static ActionMenuFactory * getInstance();

    class ActionMenuCreator {
    public:

        ActionMenuCreator() {}

        template<class DRAWER>
        ActionMenuCreator & add_menu_node() {
            ActionMenuFactory::getInstance()->m_menu_node_drawer.insert(ActionMenuNodeDrawer::SPtr(new DRAWER()));
            return *this;
        }

        template<class DRAWER>
        ActionMenuCreator & add_menu_pin() {
            ActionMenuFactory::getInstance()->m_menu_pin_drawer.insert(ActionMenuPinDrawer::SPtr(new DRAWER()));
            return *this;
        }


        operator int() { return 0; }
    };

private:
    std::set<ActionMenuNodeDrawer::SPtr > m_menu_node_drawer;
    std::set<ActionMenuPinDrawer::SPtr > m_menu_pin_drawer;

};

}
