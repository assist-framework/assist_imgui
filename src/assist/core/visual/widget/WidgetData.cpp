#include <assist/core/visual/widget/WidgetData.h>
#include <assist/core/visual/widget/WidgetFactory.h>
#include <assist/core/model/DataNode.h>

namespace assist::visual {

int defaultWidgets = WidgetFactory::RegisterClass()
.add<bool, BooleanDataWidget >()
.add<core::ListOption<std::string>, DataListOptionWidget<std::string> >()
.add<core::TRange<1,int>, RangeDataWidget<1,int> >()
.add<core::TRange<2,int>, RangeDataWidget<2,int> >()
.add<core::TRange<3,int>, RangeDataWidget<3,int> >()
.add<core::TRange<1,float>, RangeDataWidget<1,float> >()
.add<core::TRange<2,float>, RangeDataWidget<2,float> >()
.add<core::TRange<3,float>, RangeDataWidget<3,float> >()
.add<core::Filename, FilenameWidget>()

.add<std::vector<Vec3d>,VectorVecDataWidget<3,double>>()
.add<std::vector<Vec4d>,VectorVecDataWidget<4,double>>()
.add<std::vector<Vec2d>,VectorVecDataWidget<2,double>>()
.add<std::vector<Vec6d>,VectorVecDataWidget<6,double>>()
.add<std::vector<Vec3f>,VectorVecDataWidget<3,float>>()
.add<std::vector<Vec4f>,VectorVecDataWidget<4,float>>()
.add<std::vector<Vec2f>,VectorVecDataWidget<2,float>>()
.add<std::vector<Vec6f>,VectorVecDataWidget<6,float>>()
.add<std::vector<Vec2i>,VectorVecDataWidget<2,int>>()
.add<std::vector<Vec3i>,VectorVecDataWidget<3,int>>()
.add<std::vector<Vec4i>,VectorVecDataWidget<4,int>>()
.add<std::vector<Vec2u>,VectorVecDataWidget<2,unsigned>>()
.add<std::vector<Vec3u>,VectorVecDataWidget<3,unsigned>>()
.add<std::vector<Vec4u>,VectorVecDataWidget<4,unsigned>>()
.add<std::vector<float>,VectorDataWidget<float>>()
.add<std::vector<double>,VectorDataWidget<double>>()
.add<std::vector<int>,VectorDataWidget<int>>()
.add<std::vector<unsigned>,VectorDataWidget<unsigned>>()

.add<core::DataRTScheduler, DataRTSChedulerWidget>()
;



}
