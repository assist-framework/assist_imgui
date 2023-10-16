#pragma once

#include <map>
#include <vector>
#include <memory>
#include <assist/core/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/vector.h>
#include <assist/core/helper/Cast.h>

namespace assist::visual {

class MenuSelectionElement {
public:

    MenuSelectionElement() : m_redraw(true) {}

    typedef std::shared_ptr<MenuSelectionElement> SPtr;

    virtual void draw(float w,float h) = 0;

    virtual void * getVoid() = 0;

    void clear() { m_redraw = false; }

    void keep() { m_redraw = true; }

    bool need_redraw() { return m_redraw; }

private:
    bool m_redraw;
};

class MenuSelectionDrawer {
public:

    MenuSelectionDrawer()
    : m_selected_element(NULL) {}

    void setMenuSelectedElement(MenuSelectionElement::SPtr e) { m_selected_element = e; }

    MenuSelectionElement::SPtr getSelectedElement() { return m_selected_element; }

    void clearSelectedElement() { m_selected_element = NULL; }

protected:
    MenuSelectionElement::SPtr m_selected_element;
};

class MenuDrawer {
public:
    typedef std::shared_ptr<MenuDrawer> SPtr;

    virtual bool canCast(core::BaseNode::SPtr node) = 0;

    virtual void draw_tree(core::BaseNode::SPtr node, MenuSelectionDrawer *) = 0;

    virtual void draw_tab(core::BaseNode::SPtr node, MenuSelectionDrawer *) = 0;

};

class MenuNodeFactory {
public:

    static void draw_as_tree(core::BaseNode::WPtr node_wptr, MenuSelectionDrawer * );

    static void draw_as_tabs(core::BaseNode::WPtr node_wptr, MenuSelectionDrawer * );

    static MenuNodeFactory * getInstance();

    template<class DRAWER>
    static int add_menu() {
        getInstance()->m_menu_drawer.insert(MenuDrawer::SPtr(new DRAWER()));
        return 0;
    }

private:
    std::set<MenuDrawer::SPtr > m_menu_drawer;

};

}
