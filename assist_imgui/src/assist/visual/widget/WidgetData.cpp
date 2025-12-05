#include <assist/visual/widget/WidgetData.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/core/model/nodes/DataNode.h>

namespace assist::visual {

int defaultWidgets = WidgetFactory::RegisterClass()
.add_widget<BooleanDataWidget >()
.add_widget<DataListOptionWidget<std::string> >()
.add_widget<DataListOptionWidget<std::pair<std::string,std::string>> >()
.add_widget<RangeDataWidget<1,int> >()
.add_widget<RangeDataWidget<2,int> >()
.add_widget<RangeDataWidget<3,int> >()
.add_widget<RangeDataWidget<1,float> >()
.add_widget<RangeDataWidget<2,float> >()
.add_widget<RangeDataWidget<3,float> >()
.add_widget<FilenameWidget>()

.add_widget<VectorVecDataWidget<3,double>>()
.add_widget<VectorVecDataTextWidget<4,double>>()
.add_widget<VectorVecDataTextWidget<2,double>>()
.add_widget<VectorVecDataTextWidget<6,double>>()
.add_widget<VectorVecDataTextWidget<3,float>>()
.add_widget<VectorVecDataTextWidget<4,float>>()
.add_widget<VectorVecDataTextWidget<2,float>>()
.add_widget<VectorVecDataTextWidget<6,float>>()
.add_widget<VectorVecDataTextWidget<2,int>>()
.add_widget<VectorVecDataTextWidget<3,int>>()
.add_widget<VectorVecDataTextWidget<4,int>>()
.add_widget<VectorVecDataTextWidget<2,unsigned>>()
.add_widget<VectorVecDataTextWidget<3,unsigned>>()
.add_widget<VectorVecDataTextWidget<4,unsigned>>()

.add_widget<QuatDataWidget>()
.add_widget<RigidDataWidget>()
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
