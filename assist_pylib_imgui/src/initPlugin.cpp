#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/pylib/AssistPython.h>
#include <assist/visual/imgui.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::pylib::imgui {

static PyObject * get_io(PyObject */*self*/, PyObject * /*args*/) {
    return AssistPython::makePyPtr(&ImGui::GetIO());
}

static PyObject * get_draw_data(PyObject */*self*/, PyObject * /*args*/) {
    return AssistPython::makePyPtr(ImGui::GetDrawData());
}

static PyObject * list_gui(PyObject */*self*/, PyObject * /*args*/) {
    auto & entries = assist::visual::CustomGUIFactory::getEntries();
    std::cout << "Available custom gui are:";
    for (auto it = entries.cbegin();it!=entries.cend();it++) {
        std::cout << " - " << it->first << std::endl;
    }

    return AssistPython::returnNone();
}

static PyObject * create_gui(PyObject */*self*/, PyObject * args, PyObject * kwd) {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string & gui_name = *pargs->get<0>();

    assist::visual::CustomGuiContainer * c_gui_ctx = core::RootContext::getRootContext()->internalData().get_or_create<assist::visual::CustomGuiContainer>();
    visual::BaseCustomGUI * cgui = c_gui_ctx->createCustomGUI(gui_name);
    if (cgui == NULL) {
        std::string err = "Cannot create custom gui with name " + gui_name + "\n";
        auto & entries = assist::visual::CustomGUIFactory::getEntries();
        std::cout << "Available custom gui are:\n";
        for (auto it = entries.cbegin();it!=entries.cend();it++) {
            err += " - " + it->first + "\n";
        }
        return AssistPython::returnError(err);
    }

    std::string name;
    if (AssistPython::getFromKwd(name,"name",kwd)) {
        cgui->setName(name);
    }

    return AssistPython::makePyPtr(cgui);
}



static PyModuleDef * getModule() {
    static PyMethodDef module_commands[] = {
        {"get_io",  get_io, METH_NOARGS, "Open a gui"},
        {"get_draw_data",  get_draw_data, METH_NOARGS, "Open a gui"},
        {"create_gui",  reinterpret_cast<PyCFunction>(reinterpret_cast<void (*)()>(create_gui)), METH_VARARGS | METH_KEYWORDS, "Create "},
        {"list_gui",  list_gui, METH_NOARGS, "Open a gui"},
        {NULL, NULL, 0, NULL}        /* Sentinel */
    };

    static struct PyModuleDef libassist_pylib_imgui_Module = {
        PyModuleDef_HEAD_INIT,
        "pylib_imgui",   /* name of module */
        NULL, /* module documentation, may be NULL */
        -1,       /* size of per-interpreter state of the module,
                     or -1 if the module keeps state in global variables. */
        module_commands,
        NULL,
        NULL,
        NULL,
        NULL
    };

    return &libassist_pylib_imgui_Module;
}

PyMODINIT_FUNC PyInit_libassist_pylib_imgui(void) {
    static PyObject* m_assistObject = NULL;
    if (m_assistObject == NULL) m_assistObject = PyModule_Create(getModule());
    return m_assistObject;
}

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    AssistPythonModule::make_module_available(PyInit_libassist_pylib_imgui());
}

}
