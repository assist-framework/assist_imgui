#include <assist/pylib/widget/PyFunctionWidget.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/pylib/task/PyExecuteFunction.h>

namespace assist::pylib {

int PyFunctionWidgetClass = visual::WidgetFactory::RegisterWidget()
.add<PyFunctionWidget >()
.add<PyRunFunctionWidget >()
;

}
