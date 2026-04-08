#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <typeinfo>
#include <map>
#include <memory>
#include <assist/core/model/Base.h>
#include <assist/visual/widget/WidgetData.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/factory/TreeFactory.h>

namespace assist::visual {

struct WidgetFactoryTag{

    using WidgetCreator = visual::BaseWidget* (*)(core::InternalDataOwner*);

    static visual::BaseWidget* defaultWidgetCreator(core::InternalDataOwner* o) {
        if (auto data = dynamic_cast<core::BaseData*>(o)) return new GenericDataWidget(data);
        return NULL;
    }

    static WidgetCreator defaultHandler(void * data, const std::type_info & runtime_type) {
        return &defaultWidgetCreator;
    }


    // Factory pour le SAVE de n’importe quel type T
    class Factory : public assist::core::TreeFactory<
        WidgetFactoryTag,    // Tag unique
        WidgetCreator        // RETURN
    > {
    public:

        class RegisterWidget {
        public:

            RegisterWidget() {}

            template<class T,class WIDGET>
            static visual::BaseWidget* create_widget(core::InternalDataOwner* d) {
                return new WIDGET(dynamic_cast<core::BaseData*>(d));
            }

            template<class T,class WIDGET>
            static WidgetCreator widget_functor(T*) {
                return &create_widget<T,WIDGET>;
            }

            template<class WIDGET>
            RegisterWidget add() {
                typedef typename WIDGET::DATA_WIDGET DATA_WIDGET;
                Factory::add<DATA_WIDGET>(&widget_functor<DATA_WIDGET,WIDGET>);
                return RegisterWidget();
            }

            operator int() { return 0; }
        };


    };

};

using WidgetFactory=WidgetFactoryTag::Factory;

inline visual::BaseWidget::SPtr get_widget(core::InternalDataOwner * d) {
    auto w = d->internalData().template get<visual::BaseWidget>();
    if (w!=NULL) return w;

    auto widget_func = visual::WidgetFactory::invoke(d);
    if (widget_func==NULL) return NULL;

    auto widget = widget_func(d);
    if (widget==NULL) return NULL;

    auto sw = visual::BaseWidget::SPtr(widget);
    d->internalData().template set<visual::BaseWidget>(sw);
    return sw;
}

template<class T>
inline visual::BaseWidget::SPtr get_widget(std::shared_ptr<T> d) { return get_widget(d.get()); }


}
