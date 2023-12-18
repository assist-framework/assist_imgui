//#pragma once

//#include <memory>

//#include <string>
//#include <vector>
//#include <map>
//#include <algorithm>
//#include <utility>

//#include <assist/core/model/Base.h>
//#include <assist/visual/custom_gui/BaseCustomGUI.h>
//#include <assist/visual/widget/WidgetFactory.h>
//#include <assist/core/helper/BackTrace.h>
//#include <assist/core/helper/AdvancedTimer.h>
//#include <assist/core/helper/Scheduler.h>

//namespace assist::visual {

//class GuiParameters : public BaseCustomGUI {
//public:

//    GuiParameters() : m_manuallySelectedNodes(NULL)
//	{

//    }

//    void draw_node_menu(BaseCustomGUI * gui, bool isSelected) {
//        ImGui::PushID(gui);

//        if (ImGui::Selectable(gui->getName().c_str(), &isSelected))
//        {
//			m_manuallySelectedNodes = gui;
//        }


//        ImGui::PopID();
//    }


//    virtual void draw() override
//	{
////        if(ImGui::TreeNodeEx("Gui",ImGuiTreeNodeFlags_SpanAvailWidth ))
////        {
////            for (auto it = MainWindow::getMainWindows().cbegin(); it != MainWindow::getMainWindows().cend(); it++) {
//////				BaseCustomGUI * item = *it;
//////				draw_node_menu(item, m_manuallySelectedNodes == item);
////                if (ImGui::TreeNode(it->second->getName().c_str())) {

////                    ImGui::InputDouble("Frequency",&core::helper::Scheduler::getSchedulingData(it->second).m_desiredEllapsedTime);

////                    ImGui::TreePop();
////                }
////            }

////            if (ImGui::TreeNode("Key events")) {
////                ImGui::InputDouble("Frequency",&core::helper::Scheduler::getSchedulingData(MainWindow::get_gl_main_context()).m_desiredEllapsedTime);
////                ImGui::TreePop();
////            }

////            ImGui::TreePop();
////        }


//        ImGui::Separator();

////        ImGui::BeginChild("Selection", ImVec2(0, 0),true );
//		double paneWidth = ImGui::GetWindowSize().x;
//        ImGui::GetWindowDrawList()->AddRectFilled(
//            ImGui::GetCursorScreenPos(),
//            ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
//            ImColor(ImGui::GetStyle().Colors[ImGuiCol_HeaderActive]), ImGui::GetTextLineHeight() * 0.25f);


////		bool atLeastOneSelected = false;
////		ImGui::SameLine();
////		std::cout<<(ed::GetNodeCount() ? "Node editor has been loaded" : "Node editor has not been loaded" )<<std::endl;

//        if(ImGui::TreeNodeEx("Tabs",ImGuiTreeNodeFlags_SpanAvailWidth ))
//        {

////            for (auto it = CustomGuiContext::getGUIContext()->getGuiItems().cbegin(); it != CustomGuiContext::getGUIContext()->getGuiItems().cend(); it++)
////            {
////                BaseCustomGUI * item = *it;

////                draw_node_menu(item, m_manuallySelectedNodes == item);
////            }
//            ImGui::TreePop();
//        }
//		ImGui::Spacing();
//		ImGui::Separator();
//		ImGui::Spacing();

//		if(m_manuallySelectedNodes)
//            showSelection(paneWidth);

////        ImGui::EndChild();
//    }

//    void showSelection(float paneWidth) {
//        ImGui::GetWindowDrawList()->AddRectFilled(
//            ImGui::GetCursorScreenPos(),
//            ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
//            ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);

//        ImGui::Spacing(); ImGui::SameLine();
//        ImGui::TextUnformatted(m_manuallySelectedNodes->getName().c_str());

//		for (auto it = m_manuallySelectedNodes->getParams().cbegin(); it != m_manuallySelectedNodes->getParams().cend(); it++)
//		{
//			auto params = *it;

//			if (ImGui::TreeNode(params->getName().c_str()))
//			{
//				auto data = params->internalData().get<visual::WidgetData>();

//				if (data == NULL)
//				{
//					auto new_data = WidgetFactory::getFactory()->create(params);
//					params->internalData().set<WidgetData>(new_data);
//					data = new_data;
//				}

//                data->draw(ImGui::GetContentRegionAvail().x, -1);

//				ImGui::TreePop();
//			}
//		}
//		if(m_manuallySelectedNodes->getParams().empty())
//			ImGui::TextWrapped("No parameter available");


//    }




//private:

//	BaseCustomGUI * m_manuallySelectedNodes; //No need for shared pointed because if there is no nodeEditor, the item cannot be deleted;
//};

//}

