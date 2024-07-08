#pragma once

#include <assist/visual/widget/WidgetData.h>
#include <assist/core/model/DataNode.h>
#include <assist/pylib/task/PyExecuteFunction.h>
#include <assist/core/model/links/Params.h>
#include <imgui_internal.h>
#include <GLFW/glfw3.h>

namespace assist::pylib {

class PyFunctionWidget : public assist::visual::WidgetData<DataPyFunction> {
public:

    PyFunctionWidget(core::BaseDataContainer::WPtr d)
    : assist::visual::WidgetData<DataPyFunction>(d) {
        m_buf.resize(500);
    }

    void draw(float /*width*/, float /*height*/) override {
        const DataPyFunction * data = this->getValue();
        if (! data) return;

        strncpy(m_buf.data(),data->getModule().c_str(),m_buf.size());
        if (ImGui::InputText("Module", m_buf.data(), m_buf.size(), ImGuiInputTextFlags_EnterReturnsTrue)) {
            if (auto d = beginEdit()) {
                d->setModule(m_buf.data());
                endEdit();
            }
        }

        if (data->getModule().empty()) return;

        if (ImGui::BeginCombo("Function", data->getFunctionName().c_str())) {
            std::vector<assist::pylib::ModuleCommand> functions = assist::pylib::AssistPython::listPyCommands(data->getModule().c_str());
            for (unsigned n = 0; n < functions.size(); n++) {
                if (ImGui::Selectable(functions[n].toString(), functions[n].toString() == data->getFunctionName())) {
                    if (auto d = this->beginEdit()) {
                        d->setFunction(functions[n].toString());
                        this->endEdit();
                    }
                }
            }

            ImGui::EndCombo();
        }




//        std::cout << "THERE IS " << functions.size() << " function found" << std::endl;
//        for (unsigned i=0;i<functions.size();i++) {

//            std::cout << "FUNCTION = " << functions[i].toString() << std::endl;
//            functions[i].execute();

//            PyRun_SimpleString("sys.stdout.flush()");
//            PyRun_SimpleString("sys.stderr.flush()");
//        }

//        std::vector<assist::pylib::ModuleCommand> functions = assist::pylib::AssistPython::listPyCommands(d_module.getValue().c_str());
    }

private:
    unsigned m_item_current_idx_resolution;
    std::vector<char> m_buf;

};

}

