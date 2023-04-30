#include <assist/core/visual/widget/WidgetData.h>
#include <assist/core/visual/widget/WidgetFactory.h>
#include <assist/core/model/DataNode.h>

namespace assist::visual {

int defaultWidgets = WidgetFactory::RegisterClass()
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
.add<core::DataNode<std::vector<Vec3d>>,VectorVecDataWidget<3,double>>()
.add<core::DataNode<std::vector<Vec4d>>,VectorVecDataWidget<4,double>>()
.add<core::DataNode<std::vector<Vec2d>>,VectorVecDataWidget<2,double>>()
.add<core::DataNode<std::vector<Vec6d>>,VectorVecDataWidget<6,double>>()
.add<core::DataNode<std::vector<Vec3d>>,VectorVecDataWidget<3,float>>()
.add<core::DataNode<std::vector<Vec4d>>,VectorVecDataWidget<4,float>>()
.add<core::DataNode<std::vector<Vec2d>>,VectorVecDataWidget<2,float>>()
.add<core::DataNode<std::vector<Vec6d>>,VectorVecDataWidget<6,float>>()
.add<core::DataNode<std::vector<Vec2i>>,VectorVecDataWidget<2,int>>()
.add<core::DataNode<std::vector<Vec3i>>,VectorVecDataWidget<3,int>>()
.add<core::DataNode<std::vector<Vec4i>>,VectorVecDataWidget<4,int>>()
.add<core::DataNode<std::vector<Vec2u>>,VectorVecDataWidget<2,unsigned>>()
.add<core::DataNode<std::vector<Vec3u>>,VectorVecDataWidget<3,unsigned>>()
.add<core::DataNode<std::vector<Vec4u>>,VectorVecDataWidget<4,unsigned>>()
.add<core::DataNode<std::vector<float>>,VectorDataWidget<float>>()
.add<core::DataNode<std::vector<double>>,VectorDataWidget<double>>()
.add<core::DataNode<std::vector<int>>,VectorDataWidget<int>>()
.add<core::DataNode<std::vector<unsigned>>,VectorDataWidget<unsigned>>()
.add<core::DataNode<core::Filename>, FilenameWidget>()

.add<core::Params<core::DataRTScheduler>, DataRTSChedulerWidget>()
.add<core::DataNode<core::DataRTScheduler>, DataRTSChedulerWidget>()
;



}
