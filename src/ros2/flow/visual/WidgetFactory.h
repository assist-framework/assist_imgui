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
#include <ros2/flow/model/BaseNode.h>
#include <ros2/flow/visual/WidgetData.h>

namespace ros2::flow::visual {

class WidgetFactory {
public:

    static WidgetFactory * getFactory();

    class BaseCreator {
    public:
        typedef std::shared_ptr<BaseCreator> SPtr;

        virtual bool canCreate(BaseData *) = 0;

        virtual std::shared_ptr<WidgetData> create(BaseData * ) = 0;
    };

    template<class DATA,class WIDGET>
    class Creator : public BaseCreator {
    public:
        bool canCreate(BaseData * d) override {
            return dynamic_cast<DATA*>(d)!=NULL;
        }

        std::shared_ptr<WidgetData> create(BaseData * d) override {
            return std::shared_ptr<WidgetData>(new WIDGET(reinterpret_cast<DATA*>(d)));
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

    std::shared_ptr<WidgetData> create(BaseData * d) {
        for (unsigned i=0;i<getFactory()->m_creators.size();i++) {
            if (getFactory()->m_creators[i]->canCreate(d))
                return getFactory()->m_creators[i]->create(d);
        }

        return std::shared_ptr<WidgetData>(new GenericDataWidget(d));
    }

private:
    std::vector<BaseCreator::SPtr> m_creators;

    WidgetFactory() {}
};

}
