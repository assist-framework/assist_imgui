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
#include <assist/core/visual/custom_gui/CustomGUI/Utils.h>
#include <assist/core/visual/widget/WidgetFactory.h>
#include <assist/core/helper/BackTrace.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>

namespace assist::visual
{

class ObjectCreator : public BaseCustomGUI
{
public:

	ObjectCreator()
	{
		m_newObject = NULL;
	}



	virtual void draw(FlowView *fw) override
	{
		static ImVec2 openPopupPosition;


		double paneWidth = ImGui::GetWindowSize().x;

		ImGui::GetWindowDrawList()->AddRectFilled(
				ImGui::GetCursorScreenPos(),
				ImGui::GetCursorScreenPos() + ImVec2(paneWidth, ImGui::GetTextLineHeight()),
				ImColor(13, 78, 150), ImGui::GetTextLineHeight() * 0.25f);
		ImGui::Spacing();
		ImGui::SameLine();

		ImGui::TextUnformatted(std::string("Select object to create : ").c_str());

//		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8, 8));

//		ImGui::InputText("Filter", buffer, 127);
        core::BaseObjectDescription arg;

        if (draw_selection_tree("Data Nodes", NamespaceMapEntries::parse(core::factory::DataFactory::getEntries()), arg)) {
            auto entry = core::factory::DataFactory::getEntry(&arg);
            if (m_newObject) delete m_newObject;
            m_newObject = entry->_creatorFuncData();
        }

        if (draw_selection_tree("Task Nodes", NamespaceMapEntries::parse(core::factory::TaskFactory::getEntries()), arg)) {
            auto entry = core::factory::TaskFactory::getEntry(&arg);
            if (m_newObject) delete m_newObject;
            m_newObject = entry->_creatorFuncTask();
        }

        if(m_newObject) {
			ImGui::Spacing();
			ImGui::Separator();
			ImGui::Spacing();

//			ImGui::TextUnformatted("Selection");
			if(dynamic_cast<core::BaseDataNode*>(m_newObject))
			{
				ImGui::GetWindowDrawList()->AddRectFilled(
						ImGui::GetCursorScreenPos(),
						ImGui::GetCursorScreenPos() + ImGui::CalcTextSize((std::string(" Data ") + m_newObject->getTemplateName() + " " ).c_str()) ,
						ImColor(100, 100, 200), ImGui::GetTextLineHeight() * 0.25f);
				ImGui::Spacing();
				ImGui::SameLine();

				ImGui::TextUnformatted((std::string("Data ") + m_newObject->getTemplateName()).c_str());
			}
			else
			{
				ImGui::GetWindowDrawList()->AddRectFilled(
						ImGui::GetCursorScreenPos(),
						ImGui::GetCursorScreenPos() + ImGui::CalcTextSize((" "+m_newObject->getClassName()+" ").c_str() )  ,
						ImColor(100, 100, 200), ImGui::GetTextLineHeight() * 0.25f);
				ImGui::Spacing();
				ImGui::SameLine();

				ImGui::TextUnformatted(m_newObject->getClassName().c_str());
			}

			ImGui::Indent();
			visual::parametrize(m_newObject);
			ImGui::Unindent();
			ImGui::Spacing();

			ImGui::SetCursorPosX(ImGui::GetCursorPosX() + fmax(0,paneWidth - ImGui::CalcTextSize("Add to context").x - 30));
			if(ImGui::Button("Add to context"))
			{
				fw->getContext()->addObject(m_newObject);
				for(auto customGUI : CustomGuiContext::getGUIContext()->getGuiItems())
					customGUI->newObjectCreated(fw,m_newObject);
				m_newObject = NULL;
			}


		}

	}

//		ImGui::PopStyleVar();







//	std::string toLower(const std::string & str) {
//		std::locale loc;
//		std::string res = str;
//
//		for (unsigned i=0;i<str.size();i++)
//			res[i] = std::tolower(str[i],loc);
//
//		return res;
//	}
//
//


private:


//	char buffer[128];
	core::BaseNode * m_newObject;


};


}
