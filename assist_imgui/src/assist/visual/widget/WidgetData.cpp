#include <assist/visual/widget/WidgetData.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/core/model/DataNode.h>

namespace assist::visual {

int defaultWidgets = WidgetFactory::RegisterClass()
.add_data_widget<bool, BooleanDataWidget >()
.add_data_widget<core::ListOption<std::string>, DataListOptionWidget<std::string> >()
.add_data_widget<core::ListOption<std::pair<std::string,std::string>>, DataListOptionWidget<std::pair<std::string,std::string>> >()
.add_data_widget<core::TRange<1,int>, RangeDataWidget<1,int> >()
.add_data_widget<core::TRange<2,int>, RangeDataWidget<2,int> >()
.add_data_widget<core::TRange<3,int>, RangeDataWidget<3,int> >()
.add_data_widget<core::TRange<1,float>, RangeDataWidget<1,float> >()
.add_data_widget<core::TRange<2,float>, RangeDataWidget<2,float> >()
.add_data_widget<core::TRange<3,float>, RangeDataWidget<3,float> >()
.add_data_widget<core::Filename, FilenameWidget>()

.add_data_widget<std::vector<Vec3d>,VectorVecDataWidget<3,double>>()
.add_data_widget<std::vector<Vec4d>,VectorVecDataTextWidget<4,double>>()
.add_data_widget<std::vector<Vec2d>,VectorVecDataTextWidget<2,double>>()
.add_data_widget<std::vector<Vec6d>,VectorVecDataTextWidget<6,double>>()
.add_data_widget<std::vector<Vec3f>,VectorVecDataTextWidget<3,float>>()
.add_data_widget<std::vector<Vec4f>,VectorVecDataTextWidget<4,float>>()
.add_data_widget<std::vector<Vec2f>,VectorVecDataTextWidget<2,float>>()
.add_data_widget<std::vector<Vec6f>,VectorVecDataTextWidget<6,float>>()
.add_data_widget<std::vector<Vec2i>,VectorVecDataTextWidget<2,int>>()
.add_data_widget<std::vector<Vec3i>,VectorVecDataTextWidget<3,int>>()
.add_data_widget<std::vector<Vec4i>,VectorVecDataTextWidget<4,int>>()
.add_data_widget<std::vector<Vec2u>,VectorVecDataTextWidget<2,unsigned>>()
.add_data_widget<std::vector<Vec3u>,VectorVecDataTextWidget<3,unsigned>>()
.add_data_widget<std::vector<Vec4u>,VectorVecDataTextWidget<4,unsigned>>()

;



}
