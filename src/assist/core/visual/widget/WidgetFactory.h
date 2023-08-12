#pragma once

#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <sstream>
#include <typeinfo>
#include <map>
#include <set>
#include <memory>
#include <assist/core/visual/imgui.h>
#include <assist/core/model/Base.h>
#include <assist/core/visual/widget/WidgetData.h>
#include <assist/core/model/links/Params.h>

namespace assist::visual {

class WidgetFactory {
public:

    static WidgetFactory * getFactory();

    class BaseCreator {
    public:
        typedef std::shared_ptr<BaseCreator> SPtr;

        virtual bool canCreate(core::BaseDataContainer::WPtr ) = 0;

        virtual WidgetData * create(core::BaseDataContainer::WPtr ) = 0;
    };

    template<class DATA,class WIDGET>
    class Creator : public BaseCreator {
    public:
        bool canCreate(core::BaseDataContainer::WPtr d) override {
            auto data = d.lock();
            if (! data) return false;
            core::helper::CanCast::UPtr cast = core::helper::CanCast::create(data->getTypeInfo());
            return cast->canCast(typeid(DATA));
        }

        WidgetData * create(core::BaseDataContainer::WPtr d) override {
            auto data = d.lock();
            if (! data) return NULL;
            return new WIDGET(std::dynamic_pointer_cast<core::BaseTDataContainer<DATA>>(data));
        }
    };

    class RegisterClass {
    public:
        template<class DATA,class WIDGET>
        static RegisterClass add_widget() {
            getFactory()->m_creators.push_back(BaseCreator::SPtr(new Creator<DATA,WIDGET>()));
            return RegisterClass();
        }

        operator int() { return 0; }
    };

    WidgetData * create(core::BaseDataContainer::WPtr d) {
        for (unsigned i=0;i<getFactory()->m_creators.size();i++) {
            if (getFactory()->m_creators[i]->canCreate(d))
                return getFactory()->m_creators[i]->create(d);
        }

        return new GenericDataWidget(d);
    }

private:
    std::vector<BaseCreator::SPtr> m_creators;

    WidgetFactory() {}
};

}
