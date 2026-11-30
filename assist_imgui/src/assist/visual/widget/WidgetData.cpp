#include <assist/visual/widget/WidgetData.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/model/nodes/DataNode.h>

namespace assist::visual {

void GenericDataWidget::commitValue(std::string value) {
    if (dynamic_cast<core::BaseParams*>(m_data) ||
        dynamic_cast<core::BaseConnectableParam*>(m_data)) {
        // The parameter owns its cached widget. Obtain it even when this
        // widget was constructed directly through WidgetFactory.
        auto* cachedWidget = get_widget(m_data);
        const auto& internalData = m_data->internalData();
        const auto widget = std::find_if(internalData.cbegin(), internalData.cend(),
            [cachedWidget](const auto& entry) { return entry.second.get() == cachedWidget; });
        if (widget != internalData.cend()) {
            std::weak_ptr<core::InternalData> lifetime = widget->second;
            // A parameter callback can delete ports still in use by this frame's graph.
            core::helper::Scheduler::executeLater(
                [data = m_data, lifetime, value = std::move(value)] {
                    if (lifetime.expired()) return;
                    data->setValueString(value);
                    if (!lifetime.expired()) notify_user_data_edit(data);
                });
            return;
        }
    }

    m_data->setValueString(value);
    notify_user_data_edit(m_data);
}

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


.add<VectorDataWidgetTemplate<std::vector<double>,double,1>>()
.add<VectorDataWidgetTemplate<std::vector<float>,float,1>>()
.add<VectorDataWidgetTemplate<std::vector<int>,int,1>>()
.add<VectorDataWidgetTemplate<std::vector<unsigned>,unsigned,1>>()

.add<VectorDataWidgetTemplate<std::vector<Vec3d>,double,3>>()
.add<VectorDataWidgetTemplate<std::vector<Vec4d>,double,4>>()
.add<VectorDataWidgetTemplate<std::vector<Vec2d>,double,2>>()
.add<VectorDataWidgetTemplate<std::vector<Vec6d>,double,6>>()
.add<VectorDataWidgetTemplate<std::vector<Vec3f>,float,3>>()
.add<VectorDataWidgetTemplate<std::vector<Vec4f>,float,4>>()
.add<VectorDataWidgetTemplate<std::vector<Vec2f>,float,2>>()
.add<VectorDataWidgetTemplate<std::vector<Vec6f>,float,6>>()
.add<VectorDataWidgetTemplate<std::vector<Vec2i>,int,2>>()
.add<VectorDataWidgetTemplate<std::vector<Vec3i>,int,3>>()
.add<VectorDataWidgetTemplate<std::vector<Vec4i>,int,4>>()
.add<VectorDataWidgetTemplate<std::vector<Vec2u>,unsigned,2>>()
.add<VectorDataWidgetTemplate<std::vector<Vec3u>,unsigned,3>>()
.add<VectorDataWidgetTemplate<std::vector<Vec4u>,unsigned,4>>()

.add<QuatDataWidget>()
.add<RigidDataWidget>()
;

//    visual::BaseWidget* default_widget(core::InternalDataOwner * ) {
//        return NULL;
//        // return new EmptyWidget(d);
//    }

//    visual::BaseWidget* default_data_widget(core::BaseData * d) {
//        return new GenericDataWidget(d);
//    }


}
