#pragma once

#include <vector>
#include <string>
#include <assist/core/helper/Scheduler.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/imgui.h>

namespace assist::visual {

class SchedulerInspector : public assist::visual::BaseCustomGUI {
public:

    ~SchedulerInspector() override {}

    void draw(assist::visual::MainWindow *) override {
        ImGui::Text("Scheduler Inspector - Running: %s, FPS: %u",
                    core::helper::Scheduler::isRunning() ? "Yes" : "No", core::helper::Scheduler::getFPS());

        // Parcours en lecture seule
        for (auto &kv : core::helper::Scheduler::getData()) {
            const void* key = kv.first;
            const core::helper::Scheduler::SchedulingData & data = kv.second;

            // Coloration du TreeNode en fonction du statut
            ImVec4 nodeColor = ImVec4(1,1,1,1); // blanc par défaut
            if (data.m_pause) nodeColor = ImVec4(1,0.5f,0.5f,1);  // rouge clair si en pause
            else if (data.m_ellapsed > data.m_desiredEllapsedTime * 1.5) nodeColor = ImVec4(1,1,0.5f,1); // jaune si elapsed trop grand

            ImGui::PushStyleColor(ImGuiCol_Header, nodeColor);
            std::string nodeLabel = "Scheduler: " + data.m_name;
            if (ImGui::TreeNode(nodeLabel.c_str())) {
                ImGui::PopStyleColor();

                // Table pour détails
                if (ImGui::BeginTable(("table_" + std::to_string((intptr_t)key)).c_str(), 6,
                                      ImGuiTableFlags_Borders | ImGuiTableFlags_Resizable)) {

                    ImGui::TableSetupColumn("Name");
                    ImGui::TableSetupColumn("Elapsed");
                    ImGui::TableSetupColumn("Desired Ellapsed");
                    ImGui::TableSetupColumn("Pause");
                    ImGui::TableSetupColumn("FPS");
                    ImGui::TableSetupColumn("Executions");
                    ImGui::TableHeadersRow();

                    ImGui::TableNextRow();

                    // -----------------------------
                    // Name editable
                    // -----------------------------
                    ImGui::TableSetColumnIndex(0);
                    char nameBuffer[128];
                    std::snprintf(nameBuffer, sizeof(nameBuffer), "%s", data.m_name.c_str());

                    if (ImGui::InputText(("##name_" + std::to_string((intptr_t)key)).c_str(), nameBuffer, sizeof(nameBuffer))) {
                        // Passer en édition réelle via getSchedulingData
                        if (auto editable = core::helper::Scheduler::getSchedulingData(key)) {
                            editable->m_name = nameBuffer;
                        }
                    }

                    // -----------------------------
                    // Elapsed (read-only)
                    // -----------------------------
                    ImGui::TableSetColumnIndex(1);
                    ImGui::Text("%.3f", data.m_ellapsed);

                    // -----------------------------
                    // DesiredEllapsedTime editable
                    // -----------------------------
                    ImGui::TableSetColumnIndex(2);
                    double desired = data.m_desiredEllapsedTime;
                    if (ImGui::InputDouble(("##desired_" + std::to_string((intptr_t)key)).c_str(), &desired)) {
                        if (auto editable = core::helper::Scheduler::getSchedulingData(key)) {
                            editable->m_desiredEllapsedTime = desired;
                        }
                    }

                    // -----------------------------
                    // Pause editable
                    // -----------------------------
                    ImGui::TableSetColumnIndex(3);
                    bool pause = data.m_pause;
                    if (ImGui::Checkbox(("##pause_" + std::to_string((intptr_t)key)).c_str(), &pause)) {
                        if (auto editable = core::helper::Scheduler::getSchedulingData(key)) {
                            editable->m_pause = pause;
                        }
                    }

                    // -----------------------------
                    // FPS (read-only)
                    // -----------------------------
                    ImGui::TableSetColumnIndex(4);
                    ImGui::Text("%u", data.m_fps);

                    // -----------------------------
                    // Number of executions (read-only)
                    // -----------------------------
                    ImGui::TableSetColumnIndex(5);
                    ImGui::Text("%u", data.m_nexec);

                    ImGui::EndTable();
                }

                ImGui::TreePop();
            } else {
                ImGui::PopStyleColor(); // si le TreeNode n'est pas ouvert, pop quand même
            }
        }
    }
};

}
