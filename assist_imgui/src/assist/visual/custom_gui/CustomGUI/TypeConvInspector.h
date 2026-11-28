#pragma once

#include <memory>

#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <utility>

#include <assist/core/model/Base.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/factory/TypeConvFactory.h>
#include <assist/core/helper/PluginRepository.h>

namespace assist::visual {

class TypeConvInspector : public BaseCustomGUI {
public:
    const char* description() const override {
        return "List registered type conversions and filter them by source, destination or plugin.";
    }

    TypeConvInspector() {
        memset(m_buffer_plugin,0,256);
        memset(m_buffer_output,0,256);
        memset(m_buffer_input,0,256);
    }

    void draw(MainWindow *) override {
        ImGui::TextDisabled("%s", description());
        const auto& entries = core::TypeConvFactory::getInstance()->getEntries();
        ImGui::Text("%zu registered conversions", entries.size());
        if (entries.empty()) {
            ImGui::TextDisabled("No type conversions are registered by the loaded plugins.");
            return;
        }

        int flags = ImGuiTableFlags_Resizable|
                    ImGuiTableFlags_BordersInnerH |
                    ImGuiTableFlags_BordersOuterH |
                    ImGuiTableFlags_BordersInnerV |
                    ImGuiTableFlags_BordersOuterV;

        if (!ImGui::BeginTable("##typeconvInspector", 3,flags, ImVec2(ImGui::GetContentRegionAvail().x,ImGui::GetContentRegionAvail().y))) return;

//        double w_colomn = ImGui::GetContentRegionAvail().x/3;

        ImGui::TableSetupColumn("input");
        ImGui::TableSetupColumn("output");
        ImGui::TableSetupColumn("plugin");
        ImGui::TableHeadersRow();

        ImGui::TableNextRow();


        ImGui::TableSetColumnIndex(0);
//        ImGui::PushItemWidth(w_colomn);
        ImGui::InputText("##typeconveditInput", m_buffer_input, 256);
//        ImGui::PopItemWidth();
        auto filter_input = to_lower(m_buffer_input);

        ImGui::TableSetColumnIndex(1);
//        ImGui::PushItemWidth(w_colomn);
        ImGui::InputText("##typeconveditOutput", m_buffer_output, 256);
//        ImGui::PopItemWidth();
        auto filter_output = to_lower(m_buffer_output);

        ImGui::TableSetColumnIndex(2);
//        ImGui::PushItemWidth(w_colomn);
        ImGui::InputText("##typeconveditPlugin", m_buffer_plugin, 256);
//        ImGui::PopItemWidth();
        auto filter_plugin = to_lower(m_buffer_plugin);

        for (auto it=entries.cbegin();it!=entries.cend();it++) {
            core::TypeConvFactory::TypeConvEntry::SPtr entry = *it;


            std::string from = core::helper::NameDecoder::decodeFullName(entry->getFromType());
            std::string dst = core::helper::NameDecoder::decodeFullName(entry->getDstType());
            std::string plugin = core::helper::PluginRepository::getPluginName((const void*) entry->getFunc());

            if (!filter_input.empty()) {
                auto match = to_lower(from).find(filter_input);
                if (match == std::string::npos) continue;
            }

            if (!filter_output.empty()) {
                auto match = to_lower(dst).find(filter_output);
                if (match == std::string::npos) continue;
            }

            if (!filter_plugin.empty()) {
                auto match = to_lower(plugin).find(filter_plugin);
                if (match == std::string::npos) continue;
            }

            ImGui::TableNextRow();

            ImGui::TableSetColumnIndex(0);
//            ImGui::PushItemWidth(w_colomn);
            ImGui::Text("%s",from.c_str());
//            ImGui::PopItemWidth();

            ImGui::TableSetColumnIndex(1);
//            ImGui::PushItemWidth(w_colomn);
            ImGui::Text("%s",dst.c_str());
//            ImGui::PopItemWidth();

            ImGui::TableSetColumnIndex(2);
//            ImGui::PushItemWidth(w_colomn);
            ImGui::Text("%s",plugin.c_str());
//            ImGui::PopItemWidth();
        }
        ImGui::EndTable();
   }

private:
   char m_buffer_input[256];
   char m_buffer_output[256];
   char m_buffer_plugin[256];


};




}
