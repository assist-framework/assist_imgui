#pragma once
#include <memory>

#include <string>
#include <vector>
#include <assist/core/model/Base.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/core/helper/BackTrace.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/NameDecoder.h>

namespace assist::visual {

class InternalDataViewer: public BaseCustomGUI {
public:

    void draw(MainWindow *) override {
        ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(ImGui::GetWindowSize().x, ImGui::GetTextLineHeight()),
                ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);


        if(ImGui::TreeNodeEx("Context",ImGuiTreeNodeFlags_SpanAvailWidth )) {
            for (auto d : core::RootContext::getRootContext()->getDatas()) {
                draw_data_node(d);
            }

            for (auto t : core::RootContext::getRootContext()->getTasks()) {
                draw_task_node(t);
            }

            ImGui::TreePop();
        }
    }

    void draw_task_node(core::TaskNode *task) {

        if (ImGui::TreeNodeEx(task->getName())) {
            for (auto p : task->getParams()) {
                if (p->internalData().size() == 0) continue;

                if (ImGui::TreeNodeEx(p->getName())) {
                    drawInternalDatas(p->internalData());
                    ImGui::TreePop();
                }
            }

            for (auto l : task->getLinks()) {
                if (l->internalData().size() == 0) continue;

                if (ImGui::TreeNodeEx(l->getName())) {
                    drawInternalDatas(l->internalData());
                    ImGui::TreePop();
                }
            }

            // for (auto it=task->getInputSignals().cbegin();it!=task->getInputSignals().cend();it++) {
            //     if ((*it)->internalData().size() == 0) continue;

            //     if (ImGui::TreeNodeEx((*it)->getName())) {
            //         drawInternalDatas((*it)->internalData());
            //         ImGui::TreePop();
            //     }
            // }

            for (unsigned i=0;i<task->getTasks().size();i++) {
                for (auto it=task->getTasks()[i]->getOutputSignals().begin();it!=task->getTasks()[i]->getOutputSignals().end();++it) {
                    if ((*it)->internalData().size() == 0) continue;

                    if (ImGui::TreeNodeEx((*it)->getName())) {
                        drawInternalDatas((*it)->internalData());
                        ImGui::TreePop();
                    }
                }
            }


            drawInternalDatas(task->internalData());
            ImGui::TreePop();
        }
    }

    void draw_data_node(core::BaseDataNode *data) {
        if (ImGui::TreeNodeEx(data->getName())) {
            for (auto p : data->getParams()) {
                if (p->internalData().size() == 0) continue;

                if (ImGui::TreeNodeEx(p->getName())) {
                    drawInternalDatas(p->internalData());
                    ImGui::TreePop();
                }
            }

            drawInternalDatas(data->internalData());
            ImGui::TreePop();
        }
    }


    void drawInternalDatas(const core::InternalDataContainer & idc) {
        if (idc.size()==0) return;

        for (auto it = idc.cbegin(); it != idc.cend(); it++)
        {
            float size = ImGui::CalcTextSize(it->second->getClassName().c_str()).x + 30;
            ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(size, ImGui::GetTextLineHeight()),
                ImColor(ImGui::GetStyle().Colors[ImGuiCol_HeaderActive]), ImGui::GetTextLineHeight() * 0.25f);

            core::InternalData *IDWP = it->second.get();
            if (ImGui::TreeNode(it->second->getClassName().c_str()))
            {
                for (auto params : IDWP->getParams()) {
                    if (ImGui::TreeNode(params->getName())) {
                        auto widget = get_widget(params);
                        if (widget) widget->draw();
                        ImGui::TreePop();
                    }
                }
                ImGui::TreePop();
            }
        }
    }

};

}
