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
#include <assist/core/model/links/Params.h>

namespace assist::visual {

class WidgetFactory {
public:

    static WidgetFactory * getFactory();
private:
    template<class WIDGET>
    static BaseWidgetData * create_widget_for_data(core::Base::SPtr base) {
        if (auto data = std::dynamic_pointer_cast<core::BaseDataContainer>(base))
            return new WIDGET(data);
        return NULL;
    }

    template<class WIDGET>
    static BaseWidgetData * create_widget_for_base(core::Base::SPtr base) {
        return new WIDGET(base);
    }

public:
    class RegisterClass {
    public:

        RegisterClass() {}

        template<class DATA,class WIDGET>
        RegisterClass add_data_widget() {
            getFactory()->m_creators[&typeid(DATA)] = std::bind(&WidgetFactory::create_widget_for_data<WIDGET>,std::placeholders::_1);
            return RegisterClass();
        }

        template<class BASE,class WIDGET>
        RegisterClass add_base_widget() {
            getFactory()->m_creators[&typeid(BASE)] = std::bind(&WidgetFactory::create_widget_for_base<WIDGET>,std::placeholders::_1);
            return RegisterClass();
        }

        operator int() { return 0; }
    };

    BaseWidgetData::SPtr create(core::Base::WPtr d) {
        auto base = d.lock();
        if (! base) return NULL;

        auto it = m_creators.find(&base->getTypeInfo());
        if (it != m_creators.cend()) return BaseWidgetData::SPtr(it->second(base));

        if (auto data = std::dynamic_pointer_cast<core::BaseDataContainer>(base))
            return BaseWidgetData::SPtr(new GenericDataWidget(data));

        return NULL;
    }

private:
    std::map<const std::type_info*, std::function<BaseWidgetData*(core::Base::SPtr)> > m_creators;

    WidgetFactory() {}
};

}
