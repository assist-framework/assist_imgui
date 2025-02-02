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

    void draw(MainWindow *) override {

        int flags = ImGuiTableFlags_SizingFixedSame |
                    ImGuiTableFlags_NoClip |
                    //                          ImGuiTableFlags_ScrollX |
                    ImGuiTableFlags_BordersInnerH |
                    ImGuiTableFlags_BordersOuterH |
                    ImGuiTableFlags_BordersInnerV |
                    ImGuiTableFlags_BordersOuterV;

        ImGui::BeginTable("##typeconvInspector", 3,flags, ImVec2(ImGui::GetContentRegionAvail().x,ImGui::GetContentRegionAvail().y));

        for (auto it=core::TypeConvFactory::getInstance()->getEntries().cbegin();it!=core::TypeConvFactory::getInstance()->getEntries().cend();it++) {
            core::TypeConvFactory::TypeConvEntry::SPtr entry = *it;

            ImGui::TableNextRow();

            std::string from = core::helper::NameDecoder::decodeFullName(entry->getFromType());
            std::string dst = core::helper::NameDecoder::decodeFullName(entry->getDstType());
            std::string plugin = core::helper::PluginRepository::getPluginName(&entry->getFunc());

            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%s",from.c_str());
            ImGui::TableSetColumnIndex(1);
            ImGui::Text("%s",dst.c_str());
            ImGui::TableSetColumnIndex(2);
            ImGui::Text("%s",plugin.c_str());
        }
        ImGui::EndTable();
   }

};




}

