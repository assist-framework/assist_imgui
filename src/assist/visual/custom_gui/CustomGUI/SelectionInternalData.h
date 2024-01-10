#pragma once
#include <memory>

#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <utility>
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

    void draw() override {
        ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(ImGui::GetWindowSize().x, ImGui::GetTextLineHeight()),
                ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);


        std::set<core::InternalDataContainer *> other_set = assist::core::InternalDataContainer::getRegisteredInternalData();
        unsigned nb_intenral_data = 0;
        for (auto it=other_set.begin();it!=other_set.end();it++) {
            nb_intenral_data += (*it)->size();
        }

        ImGui::Spacing(); ImGui::SameLine();
        ImGui::Text("You have registered %d internal data",nb_intenral_data);

//        unsigned count_c = count_context(core::Context::getRootContext(),other_set);

//        if (count_c) {
//            std::stringstream ss;
//            ss << "Context" << ": " << count_c;
//            if(ImGui::TreeNodeEx(ss.str().c_str(),ImGuiTreeNodeFlags_SpanAvailWidth )) {
//                for (auto it=core::Context::getRootContext()->getDatas().cbegin();it!=core::Context::getRootContext()->getDatas().cend();it++) {
//                    draw_data_node((*it).get(),other_set);
//                }

//                for (auto it=core::Context::getRootContext()->getTasks().cbegin();it!=core::Context::getRootContext()->getTasks().cend();it++) {
//                    draw_task_node((*it).get(),other_set);
//                }

////                other_set.erase(&core::Context::getRootContext()->internalData());
////                drawInternalDatas(core::Context::getRootContext()->internalData());
//                ImGui::TreePop();
//            }
//        }

        unsigned  count_o = count_other(other_set);
        if (count_o) {
            std::stringstream ss;
            ss << "Other" << ": " << count_o;

            if(ImGui::TreeNodeEx(ss.str().c_str(),ImGuiTreeNodeFlags_SpanAvailWidth )) {
                for (auto it = other_set.cbegin(); it != other_set.cend(); ++it) {
                    if ((*it)->size()==0) continue;

                    std::stringstream ss;
                    ss << "Internal_data_" << (long) *(it);
                    if (ImGui::TreeNodeEx(ss.str().c_str(),ImGuiTreeNodeFlags_SpanAvailWidth)) {
                        drawInternalDatas(*(*it));
                        ImGui::TreePop();
                    }
                }
                ImGui::TreePop();
            }
        }
    }

    unsigned count_task(core::TaskNode *task, std::set<core::InternalDataContainer *> & other) {
        unsigned nb_internal = task->internalData().size();
        other.erase(&task->internalData());

        for (auto it=task->getParams().cbegin();it!=task->getParams().cend();it++) {
            nb_internal+=(*it)->internalData().size();
            other.erase(&(*it)->internalData());
        }

        for (auto it=task->getInputLinks().cbegin();it!=task->getInputLinks().cend();it++) {
            nb_internal+=(*it)->internalData().size();
            other.erase(&(*it)->internalData());
        }

        for (auto it=task->getOutputLinks().cbegin();it!=task->getOutputLinks().cend();it++) {
            nb_internal+=(*it)->internalData().size();
            other.erase(&(*it)->internalData());
        }

        for (auto it=task->getInOutputLinks().cbegin();it!=task->getInOutputLinks().cend();it++) {
            nb_internal+=(*it)->internalData().size();
            other.erase(&(*it)->internalData());
        }

        for (auto it=task->getOutputData().cbegin();it!=task->getOutputData().cend();it++) {
            nb_internal+=(*it)->internalData().size();
            other.erase(&(*it)->internalData());
        }

        for (auto it=task->getInputSignals().cbegin();it!=task->getInputSignals().cend();it++) {
            nb_internal+=(*it)->internalData().size();
            other.erase(&(*it)->internalData());
        }

        for (auto it=task->getOutputSignals().cbegin();it!=task->getOutputSignals().cend();it++) {
            nb_internal+=it->second->internalData().size();
            other.erase(&it->second->internalData());
        }

        for (auto it=task->getDataListInput().cbegin();it!=task->getDataListInput().cend();it++) {
            nb_internal+=(*it)->internalData().size();
            other.erase(&(*it)->internalData());
        }

        return nb_internal;
    }

    void draw_task_node(core::TaskNode *task, std::set<core::InternalDataContainer *> & other) {
        unsigned count = count_task(task,other);
        if (count == 0) return;

        std::stringstream ss;
        ss << task->getName() << ": " << count;
        if (ImGui::TreeNodeEx(ss.str().c_str())) {
            for (auto it=task->getParams().cbegin();it!=task->getParams().cend();it++) {
                if ((*it)->internalData().size() == 0) continue;

                if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
                    drawInternalDatas((*it)->internalData());
                    ImGui::TreePop();
                }
            }

            for (auto it=task->getInputLinks().cbegin();it!=task->getInputLinks().cend();it++) {
                if ((*it)->internalData().size() == 0) continue;

                if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
                    drawInternalDatas((*it)->internalData());
                    ImGui::TreePop();
                }
            }

            for (auto it=task->getOutputLinks().cbegin();it!=task->getOutputLinks().cend();it++) {
                if ((*it)->internalData().size() == 0) continue;

                if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
                    drawInternalDatas((*it)->internalData());
                    ImGui::TreePop();
                }
            }

            for (auto it=task->getInOutputLinks().cbegin();it!=task->getInOutputLinks().cend();it++) {
                if ((*it)->internalData().size() == 0) continue;

                if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
                    drawInternalDatas((*it)->internalData());
                    ImGui::TreePop();
                }
            }

            for (auto it=task->getOutputData().cbegin();it!=task->getOutputData().cend();it++) {
                if ((*it)->internalData().size() == 0) continue;

                if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
                    drawInternalDatas((*it)->internalData());
                    ImGui::TreePop();
                }
            }

            for (auto it=task->getInputSignals().cbegin();it!=task->getInputSignals().cend();it++) {
                if ((*it)->internalData().size() == 0) continue;

                if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
                    drawInternalDatas((*it)->internalData());
                    ImGui::TreePop();
                }
            }

            for (auto it=task->getOutputSignals().cbegin();it!=task->getOutputSignals().cend();it++) {
                if (it->second->internalData().size() == 0) continue;

                if (ImGui::TreeNodeEx(it->second->getName().c_str())) {
                    drawInternalDatas(it->second->internalData());
                    ImGui::TreePop();
                }
            }

            for (auto it=task->getDataListInput().cbegin();it!=task->getDataListInput().cend();it++) {
                if ((*it)->internalData().size() == 0) continue;

                if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
                    drawInternalDatas((*it)->internalData());
                    ImGui::TreePop();
                }
            }


            drawInternalDatas(task->internalData());
            ImGui::TreePop();
        }
    }

    unsigned count_data(core::BaseDataNode *data, std::set<core::InternalDataContainer *> & other) {
        unsigned nb_internal = data->internalData().size();
        other.erase(&data->internalData());

        for (auto it=data->getParams().cbegin();it!=data->getParams().cend();it++) {
            nb_internal+=(*it)->internalData().size();
            other.erase(&(*it)->internalData());
        }

        return nb_internal;
    }

//    unsigned count_context(core::Context * ctx,std::set<core::InternalDataContainer * > & other) {
//        unsigned nb_internal = ctx->internalData().size();
//        other.erase(&ctx->internalData());

//        for (auto it=core::Context::getRootContext()->getDatas().cbegin();it!=core::Context::getRootContext()->getDatas().cend();it++) {
//            nb_internal+=count_data((*it).get(),other);
//        }

//        for (auto it=core::Context::getRootContext()->getTasks().cbegin();it!=core::Context::getRootContext()->getTasks().cend();it++) {
//            nb_internal+=count_task((*it).get(),other);
//        }

//        return nb_internal;
//    }

    unsigned count_other(const std::set<core::InternalDataContainer * > & other) {
        unsigned nb_internal = 0;
        for (auto it=other.cbegin();it!=other.cend();it++) {
            nb_internal+=(*it)->size();
        }

        return nb_internal;
    }

    void draw_data_node(core::BaseDataNode *data,std::set<core::InternalDataContainer *> & other) {
        unsigned count = count_data(data,other);
        if (count == 0) return;

        std::stringstream ss;
        ss << data->getName() << ": " << count;

        if (ImGui::TreeNodeEx(ss.str().c_str())) {
            for (auto it=data->getParams().cbegin();it!=data->getParams().cend();it++) {
                if ((*it)->internalData().size() == 0) continue;

                if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
                    drawInternalDatas((*it)->internalData());
                    other.erase(&(*it)->internalData());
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
            float size = ImGui::CalcTextSize(it->second->getName().c_str()).x + 30;
            ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(size, ImGui::GetTextLineHeight()),
                ImColor(ImGui::GetStyle().Colors[ImGuiCol_HeaderActive]), ImGui::GetTextLineHeight() * 0.25f);

            core::InternalDataContainer::InternalDataWithParams *IDWP;
            if ((IDWP = dynamic_cast<core::InternalDataContainer::InternalDataWithParams *>(it->second.get())))
            {
                if (ImGui::TreeNode(it->second->getName().c_str()))
                {
                    for (auto it = IDWP->getParams().cbegin();it != IDWP->getParams().cend(); it++)
                    {
                        auto params = *it;

                        if (ImGui::TreeNode(params->getName().c_str())) {
                            auto data = params->internalData().get<WidgetData>().lock();

                            if (data == NULL) {
                                auto new_data = WidgetFactory::getFactory()->create(params);
                                params->internalData().set<WidgetData>(new_data);
                                data = new_data;
                            }

                            data->draw_widget(-1, -1);

                            ImGui::TreePop();
                        }
                    }
                    ImGui::TreePop();
                }
            } else {
                ImGui::MenuItem(it->second.get()->getName().c_str());
            }
        }
    }

};

}
