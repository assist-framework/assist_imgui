#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/pylib/module/AssistPythonModule.h>
#include <assist/pylib/module/AssistPythonTypes.h>
#include <assist/pylib/AssistPython.h>

namespace assist::pylib::binding {

int bind_mw = AssistPython::RegisterPyBinding()
.add<assist::visual::MainWindow>("get_id", "Get the id of the main window",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {

    assist::visual::MainWindow * mw = AssistPython::reinterpret_self<assist::visual::MainWindow>(self);
    if (mw == NULL) return AssistPython::returnError("Error the root context is not initialized");

    return AssistPython::makePy((unsigned) mw->getId());
})
.add<assist::visual::MainWindow>("add_custom_gui", "Get the id of the main window",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    assist::visual::MainWindow * mw = AssistPython::reinterpret_self<assist::visual::MainWindow>(self);
    if (mw == NULL) return AssistPython::returnError("Error the root context is not initialized");

    auto pargs = AssistPython::parseArguments<visual::BaseCustomGUI>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    visual::BaseCustomGUI *gui = pargs->get<0>();
    if (gui==NULL) {
        return AssistPython::returnError("Gui is null");
    }

    gui->setWindowId(mw->getId());
    return AssistPython::returnNone();
})
.add<assist::visual::MainWindow>("select_tab", "Select a named ImGui application tab on the next rendered frame.",
[] (PyObject * self, PyObject * args, PyObject *) -> PyObject * {
    auto *mw = AssistPython::reinterpret_self<assist::visual::MainWindow>(self);
    auto parsed = AssistPython::parseArguments<std::string>(args);
    if (!mw || !parsed->isValid()) return AssistPython::returnError(parsed->isValid() ? "Window is null" : parsed->error());
    mw->selectTab(*parsed->get<0>());
    return AssistPython::returnNone();
})
//.add_args<assist::visual::MainWindow,visual::BaseCustomGUI*>("add_custom_gui", "Get the id of the main window",
//[] (assist::visual::MainWindow * mw, visual::BaseCustomGUI* & gui) -> PyObject * {
//    gui->setWindowId(mw->getId());
//    return AssistPython::returnNone();
//})
;

}
