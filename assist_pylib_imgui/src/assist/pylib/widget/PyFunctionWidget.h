#pragma once

#include <assist/visual/widget/WidgetData.h>
#include <assist/core/model/nodes/DataNode.h>
#include <assist/pylib/task/PyExecuteFunction.h>
#include <assist/pylib/task/PyRunFunction.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/visual/imgui.h>
#include <GLFW/glfw3.h>

namespace assist::pylib {

class BasePyFunctionWidget {
public:

    BasePyFunctionWidget() {
        m_buf.resize(500);
    }

    virtual void setModule(const char * module) = 0;

    virtual void setFunction(const char * fct) = 0;

    inline void draw_widget_function(const DataPyFunction * data) {
        strncpy(m_buf.data(),data->getModule().c_str(),m_buf.size());
        if (ImGui::InputText("Module", m_buf.data(), m_buf.size(), ImGuiInputTextFlags_EnterReturnsTrue)) {
            setModule(m_buf.data());
        }

        if (data->getModule().empty()) return;

        if (ImGui::BeginCombo("Function", data->getFunctionName().c_str())) {
            std::vector<assist::pylib::ModuleCommand> functions = assist::pylib::AssistPython::listPyCommands(data->getModule().c_str());
            for (unsigned n = 0; n < functions.size(); n++) {
                if (ImGui::Selectable(functions[n].toString(), functions[n].toString() == data->getFunctionName())) {
                    setFunction(functions[n].toString());
                }
            }

            ImGui::EndCombo();
        }
    }

private:
    unsigned m_item_current_idx_resolution;
    std::vector<char> m_buf;

};

class PyFunctionWidget : public assist::visual::TBaseWidgetData<DataPyFunction>, public BasePyFunctionWidget {
public:

    PyFunctionWidget(core::DeleteNotifyer * d)
    : assist::visual::TBaseWidgetData<DataPyFunction>(d) {}

    void setModule(const char * module) override {
        if (auto d = beginEdit()) {
            d->setModule(module);
            endEdit();
        }
    }

    void setFunction(const char * fct) override {
        if (auto d = this->beginEdit()) {
            d->setFunction(fct);
            this->endEdit();
        }
    }

    void draw(float /*width*/, float /*height*/) override {
        const DataPyFunction * data = this->getValue();
        if (! data) return;
        draw_widget_function(data);
    }

};

class PyRunFunctionWidget : public assist::visual::TBaseWidget<PyRunFunction>, public BasePyFunctionWidget {
public:

    PyRunFunctionWidget(core::DeleteNotifyer * d)
    : assist::visual::TBaseWidget<PyRunFunction>(d) {}

    void setModule(const char * module) override {
        getThis()->d_function.beginEdit().setModule(module);
        getThis()->d_function.endEdit();
    }

    void setFunction(const char * fct) override {
        getThis()->d_function.beginEdit().setFunction(fct);
        getThis()->d_function.endEdit();
    }

    void draw(float /*width*/, float /*height*/) override {
        const PyRunFunction * node = this->getThis();
        if (! node) return;

        draw_widget_function(&node->d_function.getValue());
    }

};

}

