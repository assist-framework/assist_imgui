#include <chrono>
#include <mutex>
#include <filesystem>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/pylib/imgui/ImguiModule.h>
#include <assist/pylib/AssistPython.h>
#include <imgui.h>

namespace assist::pylib::imgui {

static PyObject * get_io(PyObject */*self*/, PyObject * /*args*/) {
    return AssistPython::makePyPtr(&ImGui::GetIO());
}

static PyObject * get_draw_data(PyObject */*self*/, PyObject * /*args*/) {
    return AssistPython::makePyPtr(ImGui::GetDrawData());
}

static PyObject * INDEX_SIZE(PyObject */*self*/, PyObject * /*args*/) {
    return AssistPython::makePy<unsigned>(sizeof(ImDrawIdx));
}

static PyObject * VERTEX_SIZE(PyObject */*self*/, PyObject * /*args*/) {
    return AssistPython::makePy<unsigned>(sizeof(ImDrawVert));
}
static PyModuleDef * getModule() {
    static PyMethodDef module_commands[] = {
        {"get_io",  get_io, METH_NOARGS, "Open a gui"},
        {"get_draw_data",  get_draw_data, METH_NOARGS, "Open a gui"},
        {"INDEX_SIZE",  INDEX_SIZE, METH_NOARGS, "Open a gui"},
        {"VERTEX_SIZE",  VERTEX_SIZE, METH_NOARGS, "Open a gui"},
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
    AssistPythonModule::initModule();
}

}
