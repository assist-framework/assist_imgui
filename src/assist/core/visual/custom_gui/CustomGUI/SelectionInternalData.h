#pragma once
#include <memory>

#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <utility>

#include <assist/core/model/Base.h>

#include <assist/core/visual/FlowView.h>
#include <assist/core/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/visual/widget/WidgetFactory.h>
#include <assist/core/helper/BackTrace.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/NameDecoder.h>

namespace assist::visual {

class InternalDataViewer: public BaseCustomGUI {
public:

    void draw(FlowView * fw) override {
		double paneWidth = ImGui::GetWindowSize().x;

		showSelection(fw,paneWidth);
	}

    void showSelection(FlowView * /*fw*/, float paneWidth) {
        ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
                ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);


//        std::map<core::InternalDataContainer*,bool> root_id;
//        for (auto it = assist::core::InternalDataContainer::getRegisteredInternalData().cbegin(); it != assist::core::InternalDataContainer::getRegisteredInternalData().cend(); ++it) {

//            root_id[*it]=true;
//        }

//        //we first compute the root internal data
//        //everithing that is not root can then be accessed with the roots
//        for (auto it=root_id.begin();it!=root_id.end();it++) {
//            if (! it->second) continue;
//            core::InternalDataContainer * child = dynamic_cast<assist::core::InternalDataContainer*>(it->first->getOwner());

//            if (child) root_id[child] = false;
//        }



//        unsigned nbroot = 0;
//        for (auto it=root_id.begin();it!=root_id.end();it++) {
//            if (! it->second) continue;
//            nbroot++;
//        }

//        std::cout << "NBROOT = " << nbroot << " " << assist::core::InternalDataContainer::getRegisteredInternalData().size() << std::endl;
        std::set<core::BaseDataNode *> dn_set;
        std::set<core::TaskNode *> tn_set;
        std::set<core::Context *> ctx_set;
        std::set<CustomGuiContext *> gui_set;
        std::set<core::InternalDataContainer *> other_set;

        unsigned nb_registered = 0;
        for (auto it = assist::core::InternalDataContainer::getRegisteredInternalData().cbegin(); it != assist::core::InternalDataContainer::getRegisteredInternalData().cend(); ++it) {
            if ((*it)->size() == 0) continue;

            nb_registered += (*it)->size();
            if (auto id = dynamic_cast<core::BaseDataNode *>((*it)->getOwner())) dn_set.insert(id);
            else if (auto id = dynamic_cast<core::TaskNode *>((*it)->getOwner())) tn_set.insert(id);
            else if (auto id = dynamic_cast<core::Context *>((*it)->getOwner())) ctx_set.insert(id);
            else if (auto id = dynamic_cast<CustomGuiContext *>((*it)->getOwner())) gui_set.insert(id);
            else other_set.insert(*it);
        }

        ImGui::Spacing(); ImGui::SameLine();
        ImGui::Text("You have registered %d internal data",nb_registered);

        if(ImGui::TreeNodeEx("Tasks",ImGuiTreeNodeFlags_SpanAvailWidth )) {
            for (auto it = tn_set.cbegin(); it != tn_set.cend(); ++it) {
                if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
                    drawInternalDatas(&(*it)->internalData());
                    ImGui::TreePop();
                }
            }

            ImGui::TreePop();
        }

        if(ImGui::TreeNodeEx("Data",ImGuiTreeNodeFlags_SpanAvailWidth )) {
            for (auto it = dn_set.cbegin(); it != dn_set.cend(); ++it) {
                if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
                    drawInternalDatas(&(*it)->internalData());
                    ImGui::TreePop();
                }
            }

            ImGui::TreePop();
        }

        if(ImGui::TreeNodeEx("Context",ImGuiTreeNodeFlags_SpanAvailWidth )) {
            for (auto it = ctx_set.cbegin(); it != ctx_set.cend(); ++it) {
                std::stringstream ss;
                ss << "Context_" << (long) (*it);
                if (ImGui::TreeNodeEx(ss.str().c_str())) {
                    drawInternalDatas(&(*it)->internalData());
                    ImGui::TreePop();
                }
            }

            ImGui::TreePop();
        }

        if(ImGui::TreeNodeEx("Gui",ImGuiTreeNodeFlags_SpanAvailWidth )) {
            for (auto it = gui_set.cbegin(); it != gui_set.cend(); ++it) {
                if (ImGui::TreeNodeEx((*it)->getName().c_str())) {
                    drawInternalDatas(&(*it)->internalData());
                    ImGui::TreePop();
                }
            }

            ImGui::TreePop();
        }


        if(ImGui::TreeNodeEx("Other",ImGuiTreeNodeFlags_SpanAvailWidth )) {
            for (auto it = other_set.cbegin(); it != other_set.cend(); ++it) {
                std::stringstream ss;
                ss << (long) (*it);
                if (ImGui::TreeNodeEx(ss.str().c_str(),ImGuiTreeNodeFlags_SpanAvailWidth)) {
                    drawInternalDatas(*it);
                    ImGui::TreePop();
                }
            }
        }
	}

//    void drawDatasNode(core::InternalDataContainer * idc) {
//        if (idc->size() == 0) return;
//        core::BaseDataNode * dn = dynamic_cast<core::BaseDataNode *>(idc);
//        if (dn) {
//            if (ImGui::TreeNode(dn->getName().c_str())) {
//                drawInternalDatas(idc);
//                ImGui::TreePop();
//            }
//        }
//    }


    void drawInternalDatas(const core::InternalDataContainer * idc) {
        for (auto it = idc->cbegin(); it != idc->cend(); it++)
        {
            core::InternalDataContainer::InternalDataWithParams *IDWP;
            if ((IDWP = dynamic_cast<core::InternalDataContainer::InternalDataWithParams *>(it->second.get())))
            {
                if (ImGui::TreeNode(it->second->getName().c_str()))
                {
                    for (auto it = IDWP->getParams().cbegin();it != IDWP->getParams().cend(); it++)
                    {
                        auto params = *it;

                        if (ImGui::TreeNode(params->getName().c_str())) {
                            auto data = params->internalData().get<WidgetData>();

                            if (data == NULL) {
                                auto new_data = WidgetFactory::getFactory()->create(params);
                                params->internalData().set<WidgetData>(new_data);
                                data = new_data;
                            }

                            data->draw(-1, -1);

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
