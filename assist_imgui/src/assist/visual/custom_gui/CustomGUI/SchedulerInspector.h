#pragma once

#include <algorithm>
#include <cstdio>
#include <vector>
#include <assist/core/helper/Scheduler.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/imgui.h>

namespace assist::visual {

class SchedulerInspector : public BaseCustomGUI {
public:
    const char* description() const override {
        return "Inspect scheduler activity, execution counts and timing; pause or retime individual processes.";
    }

    void draw(MainWindow*) override {
        ImGui::TextDisabled("%s", description());
        const auto& data = core::helper::Scheduler::getData();
        unsigned paused = 0;
        for (const auto& item : data) paused += item.second.m_pause ? 1u : 0u;
        ImGui::Text("Scheduler: %s", core::helper::Scheduler::isRunning() ? "running" : "stopped");
        ImGui::SameLine();
        ImGui::TextDisabled("| %u FPS | %zu processes | %u paused",
                            core::helper::Scheduler::getFPS(), data.size(), paused);
        if (data.empty()) {
            ImGui::TextDisabled("No scheduled processes.");
            return;
        }

        std::vector<std::pair<const void*, const core::helper::Scheduler::SchedulingData*>> rows;
        rows.reserve(data.size());
        for (const auto& item : data) rows.emplace_back(item.first, &item.second);
        std::sort(rows.begin(), rows.end(), [](const auto& a, const auto& b) {
            return a.second->m_name < b.second->m_name;
        });
        if (!ImGui::BeginTable("##schedulers", 7, ImGuiTableFlags_Resizable |
                ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY,
                ImVec2(0, 0))) return;
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("Process", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Status");
        ImGui::TableSetupColumn("Interval (ms)");
        ImGui::TableSetupColumn("Target (ms)");
        ImGui::TableSetupColumn("Timing");
        ImGui::TableSetupColumn("FPS");
        ImGui::TableSetupColumn("Executions");
        ImGui::TableHeadersRow();
        for (const auto& [key, value] : rows) {
            ImGui::PushID(key);
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            char name[128];
            std::snprintf(name, sizeof(name), "%s", value->m_name.c_str());
            ImGui::SetNextItemWidth(-1);
            if (ImGui::InputText("##name", name, sizeof(name)))
                if (auto* edit = core::helper::Scheduler::getSchedulingData(key))
                    edit->m_name = name;
            ImGui::TableSetColumnIndex(1);
            bool pause = value->m_pause;
            if (ImGui::Checkbox("Pause", &pause))
                if (auto* edit = core::helper::Scheduler::getSchedulingData(key)) edit->m_pause = pause;
            ImGui::TableSetColumnIndex(2);
            ImGui::Text("%.3f", value->m_ellapsed);
            ImGui::TableSetColumnIndex(3);
            double desired = value->m_desiredEllapsedTime;
            ImGui::SetNextItemWidth(-1);
            if (ImGui::InputDouble("##target", &desired, 0, 0, "%.3f"))
                if (auto* edit = core::helper::Scheduler::getSchedulingData(key))
                    edit->m_desiredEllapsedTime = std::max(0.0, desired);
            ImGui::TableSetColumnIndex(4);
            if (value->m_desiredEllapsedTime > 0) {
                const float load = static_cast<float>(value->m_ellapsed / value->m_desiredEllapsedTime);
                ImGui::ProgressBar(std::clamp(load, 0.0f, 1.0f), ImVec2(-1, 0),
                                   load > 1.0f ? "Due" : nullptr);
                if (ImGui::IsItemHovered()) ImGui::SetTooltip("Interval is %.1f%% of target", load * 100.0f);
            } else ImGui::TextDisabled("No target");
            ImGui::TableSetColumnIndex(5);
            ImGui::Text("%u", value->m_fps);
            ImGui::TableSetColumnIndex(6);
            ImGui::Text("%u", value->m_nexec);
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
};

}
