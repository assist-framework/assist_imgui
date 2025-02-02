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

    TypeConvInspector() {
        memset(m_buffer_input,0,256);
        memset(m_buffer_output,0,256);
        memset(m_buffer_input,0,256);

    }


    void draw(MainWindow *) override {

        int flags = ImGuiTableFlags_SizingFixedSame |
                    ImGuiTableFlags_NoClip |
                    //                          ImGuiTableFlags_ScrollX |
                    ImGuiTableFlags_BordersInnerH |
                    ImGuiTableFlags_BordersOuterH |
                    ImGuiTableFlags_BordersInnerV |
                    ImGuiTableFlags_BordersOuterV;

        ImGui::BeginTable("##typeconvInspector", 3,flags, ImVec2(ImGui::GetContentRegionAvail().x,ImGui::GetContentRegionAvail().y));


        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::InputText("##typeconveditInput", m_buffer_input, 256);
        auto filter_input = to_lower(m_buffer_input);

        ImGui::TableSetColumnIndex(1);
        ImGui::InputText("##typeconveditOutput", m_buffer_output, 256);
        auto filter_output = to_lower(m_buffer_output);

        ImGui::TableSetColumnIndex(2);
        ImGui::InputText("##typeconveditPlugin", m_buffer_input, 256);
        auto filter_plugin = to_lower(m_buffer_plugin);


        for (auto it=core::TypeConvFactory::getInstance()->getEntries().cbegin();it!=core::TypeConvFactory::getInstance()->getEntries().cend();it++) {
            core::TypeConvFactory::TypeConvEntry::SPtr entry = *it;


            std::string from = core::helper::NameDecoder::decodeFullName(entry->getFromType());
            std::string dst = core::helper::NameDecoder::decodeFullName(entry->getDstType());
            std::string plugin = core::helper::PluginRepository::getPluginName(&entry->getFunc());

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
            ImGui::Text("%s",from.c_str());
            ImGui::TableSetColumnIndex(1);
            ImGui::Text("%s",dst.c_str());
            ImGui::TableSetColumnIndex(2);
            ImGui::Text("%s",plugin.c_str());
        }
        ImGui::EndTable();
   }

private:
   char m_buffer_input[256];
   char m_buffer_output[256];
   char m_buffer_plugin[256];


};




}

