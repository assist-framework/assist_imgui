#pragma once

#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <sstream>
#include <typeinfo>
#include <map>
#include <set>
#include <memory>
#include <assist/core/model/Base.h>
#include <assist/visual/widget/WidgetData.h>
#include <assist/core/model/links/DataLinks.h>

namespace assist::visual {

class WidgetFactory {
public:
    static WidgetFactory * getFactory();

    class WidgetId : public core::DeleteListener, public core::InternalData {
        friend class WidgetFactory;
    public:

        WidgetId(size_t i,core::DeleteNotifyer * parent)
        : m_id(i)
        , m_parent(parent) {
            parent->addListner(this);
        }

        virtual ~WidgetId() {
            WidgetFactory::invalidate(m_id);
            m_parent->delListner(this);
        }

        typedef std::shared_ptr<WidgetId> SPtr;

        void notify_deleted(core::DeleteNotifyer * ) {
            WidgetFactory::invalidate(m_id);
        }

        size_t getId() { return m_id; }

    private:
        size_t m_id;
        core::DeleteNotifyer * m_parent;
    };

private:

    template<class WIDGET>
    static WidgetId::SPtr create_widget(core::DeleteNotifyer * base) {
        WIDGET * w = new WIDGET(base);
        size_t id = (size_t)w;
        getFactory()->m_created_widgets[id] = std::unique_ptr<BaseWidget>(w);
        return WidgetId::SPtr(new WidgetId(id,base));
    }

public:
    class RegisterClass {
    public:

        RegisterClass() {}

        template<class BASE,class WIDGET>
        RegisterClass add_widget() {
            getFactory()->m_creators[&typeid(BASE)] = std::bind(&WidgetFactory::create_widget<WIDGET>,std::placeholders::_1);
            return RegisterClass();
        }

        operator int() { return 0; }
    };

    WidgetId::SPtr create(core::DeleteNotifyer * d) {
        const std::type_info * type = &typeid(*d);
        auto it = m_creators.find(type);
        if (it != m_creators.cend()) return it->second(d);

        //Fallback on generaic datawidget
        if (auto data = dynamic_cast<core::BaseParams*>(d)) {
            GenericDataWidget * w = new GenericDataWidget(data);
            size_t id = (size_t)w;
            getFactory()->m_created_widgets[id] = std::unique_ptr<BaseWidget>(w);
            return WidgetId::SPtr(new WidgetId(id,d));
        }

        return NULL;
    }


    static bool draw(WidgetId * wid) {
        auto it = getFactory()->m_created_widgets.find(wid->m_id);
        if (it==getFactory()->m_created_widgets.cend()) return false;

        it->second->draw();
        return true;
    }

    static bool draw(WidgetId::SPtr wid) { return draw(wid.get()); }

private:
    std::map<const std::type_info*, std::function<WidgetId::SPtr(core::DeleteNotifyer *)> > m_creators;
    std::map<size_t,std::unique_ptr<BaseWidget>> m_created_widgets;

    WidgetFactory() {}

    static void invalidate(size_t wid) {
        getFactory()->m_created_widgets.erase(wid);
    }

};


template<class T>
inline visual::WidgetFactory::WidgetId::SPtr get_widget(T * d) {
    auto w = d->internalData().template get<visual::WidgetFactory::WidgetId>();
    if (w!=NULL) return w;

    auto widget = visual::WidgetFactory::getFactory()->create(d);
    if (widget != NULL) {
        d->internalData().template set<visual::WidgetFactory::WidgetId>(widget);
        return widget;
    }

    return NULL;
}

inline visual::WidgetFactory::WidgetId::SPtr get_widget(core::BaseParams::SPtr d) {
    return get_widget(d.get());
}

}
