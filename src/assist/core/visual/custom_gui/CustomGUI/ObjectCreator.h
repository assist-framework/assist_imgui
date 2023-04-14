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

	}

	virtual void draw(FlowView *fw) override
	{
		static ImVec2 openPopupPosition;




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
									fw->getContext()->createObject(entry);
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
			for (auto it = mapfactory.cbegin(); it != mapfactory.cend(); it++)
			{
				for (auto it2 = it->second.cbegin(); it2 != it->second.cend(); it2++)
				{
					if (it2->second.cbegin()->second._classname != std::string("DataNode"))
					{

						if (ImGui::TreeNodeEx(it2->second.cbegin()->second._namespace.c_str()))
						{
							for (auto it3 = it2->second.cbegin(); it3 != it2->second.cend(); it3++)
							{
								core::ClassEntry entry = it3->second;
								if (ImGui::MenuItem(entry._classname.c_str()))
								{
									fw->getContext()->createObject(entry);
								}
							}
							ImGui::TreePop();
						}
					}
				}
			}
			ImGui::TreePop();
		}

	}

//		ImGui::PopStyleVar();




	std::map<std::string,std::map<std::string,std::map<std::string,assist::core::ClassEntry> > > getFactoryMap(const std::string & buffer) {
		std::string filter = toLower(buffer);

		auto & entries = core::ObjectFactory::getInstance()->getEntries();
		std::map<std::string,std::map<std::string,std::map<std::string,assist::core::ClassEntry> > > mapfactory;

		for (auto it=entries.cbegin();it!=entries.cend();it++) {
			for (auto it2=it->second.cbegin();it2!=it->second.cend();it2++) {
				const core::ClassEntry & entry = it2->second;

				if (! filter.empty()) {
					std::string lowerclass = toLower(entry._classname);
					if (lowerclass.find(filter) == std::string::npos) continue;
				}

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


private:


	char buffer[128];


};
}