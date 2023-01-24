#include <ros2/flow/visual/WidgetData.h>
#include <ros2/flow/visual/WidgetFactory.h>
#include <ros2/flow/model/DataNode.h>

namespace ros2::flow::visual {

int defaultWidgets = WidgetFactory::RegisterClass()
.add<Params<std::string>, StringDataWidget<std::string> >()
.add<Params<double>, StringDataWidget<double> >()
.add<Params<int>, StringDataWidget<int> >()
.add<Params<unsigned>, StringDataWidget<unsigned> >()
.add<Params<bool>, BooleanDataWidget >()
.add<DataNode<bool>, BooleanDataWidget >()
.add<Params<ListOption<std::string>>, DataListOptionWidget<std::string> >()
;

}
