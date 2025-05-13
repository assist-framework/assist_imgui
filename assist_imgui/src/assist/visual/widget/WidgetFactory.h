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
private:

    template<class WIDGET>
    static BaseWidget * create_widget(core::Base::SPtr base) {
        return new WIDGET(base);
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

    BaseWidget::SPtr create(core::Base::WPtr d) {
        auto base = d.lock();
        if (! base) return NULL;

        auto it = m_creators.find(&base->getTypeInfo());
        if (it != m_creators.cend()) {
            return BaseWidget::SPtr(it->second(base));
        }

        if (auto data = std::dynamic_pointer_cast<core::BaseParams>(base)) {
            return BaseWidget::SPtr(new GenericDataWidget(data));
        }

        return NULL;
    }

private:
    std::map<const std::type_info*, std::function<BaseWidget*(core::Base::SPtr)> > m_creators;

    WidgetFactory() {}
};


inline static void draw_widget(core::InternalDataOwner::SPtr p) {
    BaseWidget::SPtr widget = p->internalData().get<BaseWidget>();
    if (widget==NULL) {
        widget = WidgetFactory::getFactory()->create(p);
        if (widget != NULL) {
            p->internalData().set<BaseWidget>(widget);
            widget->draw_widget(0,0);
        } else {
            auto generix_widget = p->internalData().get_or_create<GenericDataWidget>(p);
            generix_widget->draw_widget(0,0);
        }
    } else {
        widget->draw_widget(0,0);
    }
}

}
