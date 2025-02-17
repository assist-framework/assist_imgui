#pragma once

#include <memory>
#include <string>
#include <assist/visual/window/MainWindow.h>
#include <assist/visual/window/ImguiWindow.h>

namespace assist::visual {

class MenuBarItem {
    friend class MenuBar;
public:

    MenuBarItem()
    : m_loadedXMLElements(NULL) {}

    typedef std::shared_ptr<MenuBarItem> SPtr;

    virtual void draw_menu(MainWindow * mw) = 0;

    virtual void loadFromXml(core::helper::TreeElement::SPtr ) {}

    virtual void saveToXml(core::helper::TreeElement::SPtr ) {}

    virtual const std::string getClassName() { return core::helper::NameDecoder::decodeClassName(typeid(*this)); }

private:
    core::helper::TreeElement::SPtr m_loadedXMLElements;
};

class MenuBar : public core::InternalDataContainer::InternalData {
public:

    typedef std::shared_ptr<MenuBar> SPtr;

    void draw_menu(MainWindow * mw) {
        if (ImGui::BeginMainMenuBar()) {
            for (unsigned i=0;i<m_menus.size();i++) {
                m_menus[i]->draw_menu(mw);
            }

            ImGui::EndMainMenuBar();
        }

        ImGui::SetCursorPosY(20);
    }

    template<class MENU, class... Args>
    void addMenu(Args... args) {
        auto menu = std::shared_ptr<MenuBarItem>(new MENU(args...));
        m_menus.push_back(menu);
        initFromXML(menu.get());
    }

    inline void initFromXML(MenuBarItem * menu) {
        if (m_loadedXMLElements==NULL) return;

        //Find if internal data has already been loaded from view file
        for (unsigned i=0;i<m_loadedXMLElements->childs().size();i++) {
            if (m_loadedXMLElements->childs()[i]->Value() == menu->getClassName()) {
                auto e = m_loadedXMLElements->childs()[i];
                menu->m_loadedXMLElements = e;
                m_loadedXMLElements->removeChild(e);

                if (core::ParametricContainer* p = dynamic_cast<core::ParametricContainer*>(menu)) {
                    for (auto it=e->attributes().cbegin(); it!=e->attributes().cend(); it++) {
                        if (it->first == "id") continue;
                        if (it->first == "name") continue;

                        p->setAttribute(it->first, it->second);
                    }
                }

                menu->loadFromXml(e);
                return;
            }
        }
    }

    void loadFromXml(core::helper::TreeElement::SPtr /*currXmlElem*/) override {
        for (unsigned i=0;i<m_menus.size();i++)
            initFromXML(m_menus[i].get());
    }

    void saveToXml(core::helper::TreeElement::SPtr currXmlElem) override {
        auto menu = core::helper::TreeElement::create(getClassName());

        for (auto it = m_menus.cbegin();it!=m_menus.cend();it ++) {
            core::helper::TreeElement::SPtr component = core::helper::TreeElement::create((*it)->getClassName());

            if (auto p = std::dynamic_pointer_cast<core::ParametricContainer>(*it)) {
                for (auto itd=p->getParams().cbegin();itd!=p->getParams().cend();itd++) {
                    auto d = (*itd);
                    component->setAttribute(d->getName(), d->getValueString());
                }
            }

            (*it)->saveToXml(component);

            if (! component->childs().empty() || ! component->attributes().empty())
                menu->insertEndChild(component);
        }

        if (! menu->childs().empty()) {
            currXmlElem->insertEndChild(menu);
        }
    }

    const std::vector<MenuBarItem::SPtr> & getMenuItems() { return m_menus; }

private:
    std::vector<MenuBarItem::SPtr> m_menus;
};


}

