#include <assist/core/visual/WidgetData.h>
#include <assist/core/visual/WidgetFactory.h>
#include <assist/core/model/DataNode.h>

namespace assist::core::visual {

int defaultWidgets = WidgetFactory::RegisterClass()
.add<Params<std::string>, StringDataWidget<std::string> >()
.add<Params<double>, StringDataWidget<double> >()
.add<Params<int>, StringDataWidget<int> >()
.add<Params<unsigned>, StringDataWidget<unsigned> >()
.add<Params<bool>, BooleanDataWidget >()
.add<DataNode<bool>, BooleanDataWidget >()
.add<Params<ListOption<std::string>>, DataListOptionWidget<std::string> >()
.add<Params<TRange<1,int>>, RangeDataWidget<1,int> >()
.add<Params<TRange<2,int>>, RangeDataWidget<2,int> >()
.add<Params<TRange<3,int>>, RangeDataWidget<3,int> >()
.add<Params<TRange<1,float>>, RangeDataWidget<1,float> >()
.add<Params<TRange<2,float>>, RangeDataWidget<2,float> >()
.add<Params<TRange<3,float>>, RangeDataWidget<3,float> >()
;

}
