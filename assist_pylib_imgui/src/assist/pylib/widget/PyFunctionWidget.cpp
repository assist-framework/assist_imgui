#include <assist/pylib/widget/PyFunctionWidget.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/pylib/task/PyExecuteFunction.h>

namespace assist::pylib {

int PyFunctionWidgetClass = visual::WidgetFactory::RegisterClass()
.add_widget<PyFunctionWidget >()
.add_widget<PyRunFunctionWidget >()
;

}
