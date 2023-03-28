#include <assist/core/visual/WidgetFactory.h>

namespace assist::core::visual {

static WidgetFactory * s_factory = NULL;

WidgetFactory * WidgetFactory::getFactory() {
    if (s_factory == NULL) s_factory = new WidgetFactory();
    return s_factory;
}

}
