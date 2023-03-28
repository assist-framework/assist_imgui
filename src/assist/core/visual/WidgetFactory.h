#pragma once

#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <sstream>
#include <typeinfo>
#include <map>
#include <set>
#include <memory>
#include <imgui.h>
#include <assist/core/model/Base.h>
#include <assist/core/visual/WidgetData.h>
#include <assist/core/model/Params.h>

namespace assist::core::visual {

class WidgetFactory {
public:

    static WidgetFactory * getFactory();

    class BaseCreator {
    public:
        typedef std::shared_ptr<BaseCreator> SPtr;

        virtual bool canCreate(BaseDataContainer *) = 0;

        virtual WidgetData * create(BaseDataContainer * ) = 0;
    };

    template<class DATA,class WIDGET>
    class Creator : public BaseCreator {
    public:
        bool canCreate(BaseDataContainer * d) override {
            return dynamic_cast<DATA*>(d)!=NULL;
        }

        WidgetData * create(BaseDataContainer * d) override {
            return new WIDGET(reinterpret_cast<DATA*>(d));
//            return new WIDGET(dynamic_cast<DATA*>(d));
        }
    };

    class RegisterClass {
    public:
        template<class DATA,class WIDGET>
        static RegisterClass add() {
            getFactory()->m_creators.push_back(BaseCreator::SPtr(new Creator<DATA,WIDGET>()));
            return RegisterClass();
        }

        operator int() { return 0; }
    };

    WidgetData * create(BaseDataContainer * d) {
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
