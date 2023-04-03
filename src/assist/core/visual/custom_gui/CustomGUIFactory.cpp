#include <assist/core/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual {

static CustomGUIFactory * s_factory = NULL;

CustomGUIFactory * CustomGUIFactory::getFactory() {
    if (s_factory == NULL) s_factory = new CustomGUIFactory();
    return s_factory;
}

}
