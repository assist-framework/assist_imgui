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

//class WidgetFactory {
//public:
//    static WidgetFactory * getFactory();

//private:

//    template<class WIDGET>
//    static visual::BaseWidget * create_widget(core::Base * base) {
//        return new WIDGET(base);
//    }

//public:
//    class RegisterClass {
//    public:

//        RegisterClass() {}

//        template<class WIDGET>
//        RegisterClass add_widget() {
//            typedef typename WIDGET::DATA_WIDGET DATA_WIDGET;

//            getFactory()->m_creators[&typeid(DATA_WIDGET)] = std::bind(&WidgetFactory::create_widget<WIDGET>,std::placeholders::_1);
//            return RegisterClass();
//        }

//        operator int() { return 0; }
//    };

//    visual::BaseWidget::SPtr create(core::InternalDataOwner * d) {
//        auto it = m_creators.find(&d->getTypeInfo());
//        if (it != m_creators.cend()) {
//            visual::BaseWidget::SPtr widget(it->second(d));
//            d->internalData().set<visual::BaseWidget>(widget);
//            return widget;
//        }

//        //Fallback on generaic datawidget
//        if (auto data = dynamic_cast<core::BaseData*>(d)) {
//            visual::BaseWidget::SPtr widget(new GenericDataWidget(data));
//            d->internalData().set<visual::BaseWidget>(widget);
//            return widget;
//        }

//        return NULL;
//    }

//private:
//    std::map<const std::type_info*, std::function<visual::BaseWidget*(core::Base *)> > m_creators;

//    WidgetFactory() {}

//};

struct WidgetFactoryTag{

    static visual::BaseWidget* defaultHandler(void * /*data*/, const std::type_info & runtime_type) {
        // not found in top-level children
        std::cerr << "[WidgetFactoryTag] : Cannot find handler for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type)
                  << std::endl;
        return NULL;
    }

};

// Factory pour le SAVE de n’importe quel type T
class WidgetFactory : public assist::core::TreeFactory<
    struct WidgetFactoryTag,    // Tag unique
    visual::BaseWidget*                 // RETURN
> {
public:

    class RegisterClass {
    public:

        RegisterClass() {}

        template<class T,class WIDGET>
        static visual::BaseWidget* create_widget(core::ConnectableData<T> * d) {
            return new WIDGET(d);
        }

        template<class WIDGET>
        RegisterClass add_widget() {
            typedef typename WIDGET::DATA_WIDGET DATA_WIDGET;
            WidgetFactory::add<core::ConnectableData<DATA_WIDGET>>(&create_widget<DATA_WIDGET,WIDGET>);
            return RegisterClass();
        }

        operator int() { return 0; }
    };


};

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
