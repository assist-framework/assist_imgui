#include <assist/pylib/widget/PyFunctionWidget.h>
#include <assist/visual/widget/WidgetFactory.h>

namespace assist::pylib {

int PyFunctionWidgetClass = visual::WidgetFactory::RegisterClass()
.add_widget<DataPyFunction, PyFunctionWidget >()
;

}
