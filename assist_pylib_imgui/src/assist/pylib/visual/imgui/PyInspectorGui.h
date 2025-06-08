#pragma once

#include <assist/core/model/Base.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/Utils.h>

#include <assist/visual/widget/WidgetFactory.h>
#include <assist/core/helper/BackTrace.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/visual/custom_gui/CustomGUI/NamespaceMapEntries.h>
#include <assist/pylib/module/AssistPythonModule.h>

namespace assist::visual::imgui {

class PyInspectorGui : public visual::BaseCustomGUI {
public:

    PyInspectorGui() {}

    void draw(visual::MainWindow *) {
        const pylib::AssistPythonModule::FactoryMethods & fact = pylib::AssistPythonModule::getFactoryMethods();

        for (auto it=fact.cbegin();it!=fact.cend();it++) {
            ImGui::Text("%s",core::helper::NameDecoder::decodeFullName(*it->first).c_str());
        }
    }


};




}

