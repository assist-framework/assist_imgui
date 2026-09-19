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

    void draw(visual::MainWindow *) override {
        ImGui::BeginTabBar("PyInspectorTabs",ImGuiTabBarFlags_Reorderable);
        if (ImGui::BeginTabItem("Registered Methods")) {
            showRegisteredMethods();
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Runtime Built Methods")) {
            showBuiltMethods();
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Registered Attributes")) {
            showRegisteredAttributes();
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Runtime Built Attributes")) {
            showBuiltAttributes();
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }

    void showRegisteredMethods() {
        const pylib::AssistPythonModule::FactoryMethods & fact = pylib::AssistPythonModule::getFactoryMethods();

        for (auto it=fact.cbegin();it!=fact.cend();it++) {
            if (ImGui::TreeNode(core::helper::NameDecoder::decodeFullName(*it->first).c_str())) {
                for (auto it_f = it->second.cbegin();it_f!=it->second.cend();it_f++) {
                    ImGui::Text("%s : %s",it_f->first.c_str(),it_f->second->getHelp().c_str());
                }
                ImGui::TreePop();
            }
        }
    }


    void showBuiltMethods() {
        auto & fact = pylib::AssistPythonModule::getBuiltMethodDef();

        for (auto it=fact.cbegin();it!=fact.cend();it++) {
            if (ImGui::TreeNode(core::helper::NameDecoder::decodeFullName(it->first).c_str())) {
                for (unsigned i=0;i<it->second.size();i++) {
                    if (it->second[i].ml_name) ImGui::Text("%s : %s",it->second[i].ml_name,it->second[i].ml_doc);
                    else ImGui::Text("NULL");
                }

                ImGui::TreePop();
            }
        }
    }

    void showRegisteredAttributes() {
        auto & fact = pylib::AssistPythonModule::getFactoryAttributes();

        for (auto it=fact.cbegin();it!=fact.cend();it++) {
            if (ImGui::TreeNode(core::helper::NameDecoder::decodeFullName(*it->first).c_str())) {
                ImGui::Text("Nb functions %u",(unsigned) it->second.size());
                ImGui::TreePop();
            }
        }
    }


    void showBuiltAttributes() {
        auto & fact = pylib::AssistPythonModule::getBuiltAttributeDef();

        for (auto it=fact.cbegin();it!=fact.cend();it++) {
            if (ImGui::TreeNode(core::helper::NameDecoder::decodeFullName(it->first).c_str())) {
                for (unsigned i=0;i<it->second.size();i++) {
                    PyGetSetDef * data = it->second.data();
                    if (data[i].name) ImGui::Text("%s : %s",data[i].name,data[i].doc);
                    else ImGui::Text("NULL");
                }

                ImGui::TreePop();
            }
        }

    }

};




}

