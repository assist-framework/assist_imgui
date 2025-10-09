#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <typeinfo>
#include <map>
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
    static visual::BaseWidget * create_widget(core::Base * base) {
        return new WIDGET(base);
    }

public:
    class RegisterClass {
    public:

        RegisterClass() {}

        template<class WIDGET>
        RegisterClass add_widget() {
            typedef typename WIDGET::DATA_WIDGET DATA_WIDGET;

            getFactory()->m_creators[&typeid(DATA_WIDGET)] = std::bind(&WidgetFactory::create_widget<WIDGET>,std::placeholders::_1);
            return RegisterClass();
        }

        operator int() { return 0; }
    };

    visual::BaseWidget::SPtr create(core::InternalDataOwner * d) {
        auto it = m_creators.find(&d->getTypeInfo());
        if (it != m_creators.cend()) {
            visual::BaseWidget::SPtr widget(it->second(d));
            d->internalData().set<visual::BaseWidget>(widget);
            return widget;
        }

        //Fallback on generaic datawidget
        if (auto data = dynamic_cast<core::BaseData*>(d)) {
            visual::BaseWidget::SPtr widget(new GenericDataWidget(data));
            d->internalData().set<visual::BaseWidget>(widget);
            return widget;
        }

        return NULL;
    }

private:
    std::map<const std::type_info*, std::function<visual::BaseWidget*(core::Base *)> > m_creators;

    WidgetFactory() {}

};

inline visual::BaseWidget::SPtr get_widget(core::InternalDataOwner * d) {
    auto w = d->internalData().template get<visual::BaseWidget>();
    if (w!=NULL) return w;

    auto widget = visual::WidgetFactory::getFactory()->create(d);
    if (widget != NULL) return widget;

    return NULL;
}

template<class T>
inline visual::BaseWidget::SPtr get_widget(std::shared_ptr<T> d) { return get_widget(d.get()); }


}
