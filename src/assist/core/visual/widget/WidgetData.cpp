#include <assist/core/visual/widget/WidgetData.h>
#include <assist/core/visual/widget/WidgetFactory.h>
#include <assist/core/model/DataNode.h>

namespace assist::visual {

int defaultWidgets = WidgetFactory::RegisterClass()
.add<core::Params<std::string>, StringDataWidget<std::string> >()
.add<core::Params<double>, StringDataWidget<double> >()
.add<core::Params<int>, StringDataWidget<int> >()
.add<core::Params<unsigned>, StringDataWidget<unsigned> >()
.add<core::Params<bool>, BooleanDataWidget >()
.add<core::DataNode<bool>, BooleanDataWidget >()
.add<core::Params<core::ListOption<std::string>>, DataListOptionWidget<std::string> >()
.add<core::Params<core::TRange<1,int>>, RangeDataWidget<1,int> >()
.add<core::Params<core::TRange<2,int>>, RangeDataWidget<2,int> >()
.add<core::Params<core::TRange<3,int>>, RangeDataWidget<3,int> >()
.add<core::Params<core::TRange<1,float>>, RangeDataWidget<1,float> >()
.add<core::Params<core::TRange<2,float>>, RangeDataWidget<2,float> >()
.add<core::Params<core::TRange<3,float>>, RangeDataWidget<3,float> >()
.add<core::Params<core::Filename>, FilenameWidget>()
;

}
