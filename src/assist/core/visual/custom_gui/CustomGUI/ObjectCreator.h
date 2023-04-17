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
		std::map<std::string,//namespace
				std::map<std::string,//class name
						std::map<std::string,//templatename
								assist::core::ClassEntry> > >  mapfactory = getFactoryMap(std::string(""));
//								assist::core::ClassEntry> > >  mapfactory = getFactoryMap(std::string(buffer));


		if (ImGui::TreeNodeEx("DataNode"))
		{
			for (auto it = mapfactory.cbegin(); it != mapfactory.cend(); it++)
			{
				if (it->second.empty()) continue;
				for (auto it2 = it->second.cbegin(); it2 != it->second.cend(); it2++)
				{
					if (it2->second.cbegin()->second._classname == std::string("DataNode"))
					{
						std::string nameSpace = it2->second.cbegin()->second._namespace;
						if(nameSpace.empty()) nameSpace = "atomic types";

						if (ImGui::TreeNodeEx(nameSpace.c_str()))
						{
							for (auto it3 = it2->second.cbegin(); it3 != it2->second.cend(); it3++)
							{
								core::ClassEntry entry = it3->second;
								if (ImGui::MenuItem(entry._templateName.c_str()))
								{
									m_newObject = core::ObjectFactory::getInstance()->createObject(entry);
								}
							}
							ImGui::TreePop();
						}
						//						}

					}
				}
			}
			ImGui::TreePop();
		}
		if (ImGui::TreeNodeEx("TaskNode"))
		{
			std::vector<std::string> nonEmptyNamespace;
			nonEmptyNamespace.reserve(mapfactory.size());
			for (auto it = mapfactory.cbegin(); it != mapfactory.cend(); it++)
			{
				for (auto it2 = it->second.cbegin(); it2 != it->second.cend(); it2++)
				{
					if (it2->second.cbegin()->second._classname != std::string("DataNode"))
					{
						if((nonEmptyNamespace.size() && nonEmptyNamespace.back() != it->first) || nonEmptyNamespace.empty() )
							nonEmptyNamespace.push_back(it->first);
					}
				}
			}
			for (auto np : nonEmptyNamespace )
			{
				if (ImGui::TreeNodeEx(np.c_str()))
				{
					for (auto it2 = mapfactory[np].cbegin(); it2 != mapfactory[np].cend(); it2++)
					{
						if (it2->second.cbegin()->second._classname != std::string("DataNode"))
						{
							for (auto it3 = it2->second.cbegin(); it3 != it2->second.cend(); it3++)
							{
								core::ClassEntry entry = it3->second;
								if (ImGui::MenuItem(entry._classname.c_str()))
								{
									m_newObject = core::ObjectFactory::getInstance()->createObject(entry);
								}
							}
						}
					}
					ImGui::TreePop();
				}
			}
			ImGui::TreePop();
		}

		if(m_newObject)
		{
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
			parametrize(m_newObject);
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




	std::map<std::string,std::map<std::string,std::map<std::string,assist::core::ClassEntry> > > getFactoryMap(const std::string & buffer) {
//		std::string filter = toLower(buffer);

		auto & entries = core::ObjectFactory::getInstance()->getEntries();
		std::map<std::string,std::map<std::string,std::map<std::string,assist::core::ClassEntry> > > mapfactory;

		for (auto it=entries.cbegin();it!=entries.cend();it++) {
			for (auto it2=it->second.cbegin();it2!=it->second.cend();it2++) {
				const core::ClassEntry & entry = it2->second;

//				if (! filter.empty()) {
//					std::string lowerclass = toLower(entry._classname);
//					if (lowerclass.find(filter) == std::string::npos) continue;
//				}

//				if((entry._classname == std::string("DataNode"))&&(entry._templateName.size()>6))
//				{
//					if(entry._templateName.substr(0,6)==std::string("ros2::"))
//					{
//						mapfactory[entry._templateName.substr(0,entry._templateName.find("::",7))][entry._classname][entry._templateName] = entry;
//						continue;
//					}
//				}

				mapfactory[entry._namespace][entry._classname][entry._templateName] = entry;

			}
		}
		return mapfactory;
	}


	std::string toLower(const std::string & str) {
		std::locale loc;
		std::string res = str;

		for (unsigned i=0;i<str.size();i++)
			res[i] = std::tolower(str[i],loc);

		return res;
	}


	void parametrize(core::ParametricObject* po)
	{
		for (auto it = po->getParams().cbegin(); it != po->getParams().cend(); it++)
		{
			auto params = *it;

			if (ImGui::TreeNode(params->getName().c_str()))
			{
				auto data = params->internalData().get<visual::WidgetData>();

				if (data == NULL)
				{
					auto new_data = WidgetFactory::getFactory()->create(params);
					params->internalData().set<WidgetData>(new_data);
					data = new_data;
				}

				data->draw(ImGui::GetWindowContentRegionWidth(), -1);

				ImGui::TreePop();
			}
		}
		if(po->getParams().empty())
			ImGui::TextWrapped("No parameter available");

	}


private:


	char buffer[128];
	core::BaseNode * m_newObject;


};


}