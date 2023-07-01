#include <assist/core/visual/widget/WidgetData.h>
#include <assist/core/visual/widget/WidgetFactory.h>
#include <assist/core/model/DataNode.h>

namespace assist::visual {

int defaultWidgets = WidgetFactory::RegisterClass()
.add_widget<bool, BooleanDataWidget >()
.add_widget<core::ListOption<std::string>, DataListOptionWidget<std::string> >()
.add_widget<core::ListOption<std::pair<std::string,std::string>>, DataListOptionWidget<std::pair<std::string,std::string>> >()
.add_widget<core::TRange<1,int>, RangeDataWidget<1,int> >()
.add_widget<core::TRange<2,int>, RangeDataWidget<2,int> >()
.add_widget<core::TRange<3,int>, RangeDataWidget<3,int> >()
.add_widget<core::TRange<1,float>, RangeDataWidget<1,float> >()
.add_widget<core::TRange<2,float>, RangeDataWidget<2,float> >()
.add_widget<core::TRange<3,float>, RangeDataWidget<3,float> >()
.add_widget<core::Filename, FilenameWidget>()

.add_widget<std::vector<Vec3d>,VectorVecDataTextWidget<3,double>>()
.add_widget<std::vector<Vec4d>,VectorVecDataTextWidget<4,double>>()
.add_widget<std::vector<Vec2d>,VectorVecDataTextWidget<2,double>>()
.add_widget<std::vector<Vec6d>,VectorVecDataTextWidget<6,double>>()
.add_widget<std::vector<Vec3f>,VectorVecDataTextWidget<3,float>>()
.add_widget<std::vector<Vec4f>,VectorVecDataTextWidget<4,float>>()
.add_widget<std::vector<Vec2f>,VectorVecDataTextWidget<2,float>>()
.add_widget<std::vector<Vec6f>,VectorVecDataTextWidget<6,float>>()
.add_widget<std::vector<Vec2i>,VectorVecDataTextWidget<2,int>>()
.add_widget<std::vector<Vec3i>,VectorVecDataTextWidget<3,int>>()
.add_widget<std::vector<Vec4i>,VectorVecDataTextWidget<4,int>>()
.add_widget<std::vector<Vec2u>,VectorVecDataTextWidget<2,unsigned>>()
.add_widget<std::vector<Vec3u>,VectorVecDataTextWidget<3,unsigned>>()
.add_widget<std::vector<Vec4u>,VectorVecDataTextWidget<4,unsigned>>()
//.add_widget<std::vector<float>,VectorDataWidget<float>>()
//.add_widget<std::vector<double>,VectorDataWidget<double>>()
//.add_widget<std::vector<int>,VectorDataWidget<int>>()
//.add_widget<std::vector<unsigned>,VectorDataWidget<unsigned>>()

.add_widget<core::DataRTScheduler, DataRTSChedulerWidget>()
;



}
