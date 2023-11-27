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

    template<class DATA,class WIDGET>
    static WidgetData * create(core::BaseDataContainer::WPtr d) {
        auto data = d.lock();
        if (! data) return NULL;
        return new WIDGET(std::dynamic_pointer_cast<core::BaseTDataContainer<DATA>>(data));
    }

    class RegisterClass {
    public:

        RegisterClass() {}

        template<class DATA,class WIDGET>
        RegisterClass add_widget() {
            getFactory()->m_creators[&typeid(DATA)] = std::bind(&WidgetFactory::create<DATA,WIDGET>,std::placeholders::_1);
            return RegisterClass();
        }

        operator int() { return 0; }
    };

    WidgetData * create(core::BaseDataContainer::WPtr d) {
        auto data = d.lock();
        if (! data) return NULL;

        auto it = m_creators.find(&data->getTypeInfo());
        if (it == m_creators.cend()) return new GenericDataWidget(d);
        else return it->second(d);
    }

private:
    std::map<const std::type_info*, std::function<WidgetData*(core::BaseDataContainer::WPtr)> > m_creators;

    WidgetFactory() {}
};

}
