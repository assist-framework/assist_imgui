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

    static visual::BaseWidget* defaultHandler(void * /*data*/, const std::type_info & runtime_type) {
        // not found in top-level children
        std::cerr << "[WidgetFactoryTag] : Cannot find handler for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type)
                  << std::endl;
        return NULL;
    }


    // Factory pour le SAVE de n’importe quel type T
    class Factory : public assist::core::TreeFactory<
        WidgetFactoryTag,    // Tag unique
        visual::BaseWidget*                 // RETURN
    > {
    public:

        class RegisterWidget {
        public:

            RegisterWidget() {}

            template<class T,class WIDGET>
            static visual::BaseWidget* create_widget(core::TBaseData<T> * d) {
                return new WIDGET(d);
            }

            template<class WIDGET>
            RegisterWidget add() {
                typedef typename WIDGET::DATA_WIDGET DATA_WIDGET;
                Factory::add<core::TBaseData<DATA_WIDGET>>(&create_widget<DATA_WIDGET,WIDGET>);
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

    auto widget = visual::WidgetFactory::invoke(d);
    if (widget==NULL) return NULL;

    auto sw = visual::BaseWidget::SPtr(widget);
    d->internalData().template set<visual::BaseWidget>(sw);
    if (widget != NULL) return sw;

    return NULL;
}

template<class T>
inline visual::BaseWidget::SPtr get_widget(std::shared_ptr<T> d) { return get_widget(d.get()); }


}
