#include <assist/visual/widget/WidgetFactory.h>

namespace assist::visual {

//static WidgetFactory * s_factory = NULL;

//WidgetFactory * WidgetFactory::getFactory() {
//    if (s_factory == NULL) s_factory = new WidgetFactory();
//    return s_factory;
//}


WidgetFactoryTag::WidgetCreator create_dataWidget(core::BaseData * d) {
    return WidgetFactory::invoke(d,d->getDataTypeInfo());
}

static void initPlugin(void);
static void initPlugin(void) {
    WidgetFactory::Factory::add<core::BaseData>(&create_dataWidget);
}

// Run at shared-library load on MSVC, Apple Clang and GCC alike.
static const bool widgetFactoryAutoregistered = []() {
    initPlugin();
    return true;
}();

}
