#include <assist/pylib/widget/PyFunctionWidget.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/pylib/task/PyRunFunction.h>

namespace assist::pylib {

int PyFunctionWidgetClass = visual::WidgetFactory::RegisterClass()
.add_widget<DataPyFunction, PyFunctionWidget >()
.add_widget<PyRunFunction, PyRunFunctionWidget >()
;

}
