#include <assist/visual/widget/WidgetData.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/core/model/nodes/DataNode.h>

namespace assist::visual {

int defaultWidgets = WidgetFactory::RegisterWidget()
.add<BooleanDataWidget >()
.add<DataListOptionWidget<std::string> >()
.add<DataListOptionWidget<std::pair<std::string,std::string>> >()
.add<RangeDataWidget<1,int> >()
.add<RangeDataWidget<2,int> >()
.add<RangeDataWidget<3,int> >()
.add<RangeDataWidget<1,float> >()
.add<RangeDataWidget<2,float> >()
.add<RangeDataWidget<3,float> >()
.add<FilenameWidget>()

.add<VectorVecDataWidget<3,double>>()
.add<VectorVecDataTextWidget<4,double>>()
.add<VectorVecDataTextWidget<2,double>>()
.add<VectorVecDataTextWidget<6,double>>()
.add<VectorVecDataTextWidget<3,float>>()
.add<VectorVecDataTextWidget<4,float>>()
.add<VectorVecDataTextWidget<2,float>>()
.add<VectorVecDataTextWidget<6,float>>()
.add<VectorVecDataTextWidget<2,int>>()
.add<VectorVecDataTextWidget<3,int>>()
.add<VectorVecDataTextWidget<4,int>>()
.add<VectorVecDataTextWidget<2,unsigned>>()
.add<VectorVecDataTextWidget<3,unsigned>>()
.add<VectorVecDataTextWidget<4,unsigned>>()

.add<QuatDataWidget>()
.add<RigidDataWidget>()
;

    visual::BaseWidget* default_widget(core::InternalDataOwner * ) {
        return NULL;
        // return new EmptyWidget(d);
    }

    visual::BaseWidget* default_data_widget(core::BaseData * d) {
        return new GenericDataWidget(d);
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        WidgetFactory::add<core::InternalDataOwner>(&default_widget);
        WidgetFactory::add<core::BaseData>(&default_data_widget);
    }

}
