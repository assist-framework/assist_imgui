#pragma once

#include <assist/core/model/Base.h>
#include <imgui.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/core/Context.h>

namespace assist::visual {

static inline bool testCtrl_plus_Key(ImGuiKey imKey)
{
    static int s_state = 0;
    if( s_state == 0 )
    {
        if( ImGui::GetKeyPressedAmount(ImGuiKey_LeftCtrl,1000,1) || ImGui::IsKeyDown(ImGuiKey_LeftCtrl)
            || ImGui::GetKeyPressedAmount(ImGuiKey_RightCtrl,1000,1) || ImGui::IsKeyDown(ImGuiKey_RightCtrl))
            s_state = 1;
    }
    if( s_state == 1 )
    {
        if(ImGui::GetKeyPressedAmount(imKey,1000,1))
            s_state = 2;
        else if(!ImGui::IsKeyDown(ImGuiKey_LeftCtrl) && !ImGui::IsKeyDown(ImGuiKey_RightCtrl))
            s_state = 0;
    }
    if( s_state == 2 )
    {
        s_state = 0;
        return true;
    }
    return false;
}

//    static inline void parametrize(core::ParametricObject::WPtr p)
//	{
//        auto po = p.lock();
//        if (!po) return;

//        core::BaseDataContainer::SPtr dataNode;
//        if ((dataNode = std::dynamic_pointer_cast<core::BaseDataContainer>(po))) {
//            if (ImGui::TreeNode("Value")) {
//                auto data = dataNode->internalData().get<WidgetData>();
//                if (data) data->draw(ImGui::GetContentRegionAvail().x,-1);
//                else {
//                    auto new_data = WidgetFactory::getFactory()->create(dataNode);
//                    dataNode->internalData().set<WidgetData>(new_data);
//                    new_data->draw(ImGui::GetContentRegionAvail().x,-1);
//                }

//                ImGui::TreePop();
//            }
//        }
//		for (auto it = po->getParams().cbegin(); it != po->getParams().cend(); it++)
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
//		if(po->getParams().empty())
//			ImGui::TextWrapped("No parameter available");

//	}


    struct NamespaceMapEntries {
    public:
        typedef std::shared_ptr<NamespaceMapEntries> SPtr;

        static NamespaceMapEntries::SPtr parse(const core::ObjectFactory * factory) {
            NamespaceMapEntries::SPtr sptr(new NamespaceMapEntries());

            for (auto it=factory->iterator();!it->end();it->next()) {
                core::ClassEntry::SPtr entry = it->get();

                sptr->add(entry->_namespaceName,
                          entry->_className,
                          entry->_templateName,
                          entry->_namespaceName);
            }

            return sptr;
        }

        //classname --> vec<template...>
        std::map<std::string, std::pair<std::string,std::vector<std::string> > > m_class_template;
        std::map<std::string, SPtr > m_childs;

    private:
        void add(const std::string & split_name_space,const std::string & class_name, const std::string & template_name, const std::string & full_namespace) {
            if (split_name_space.empty()) {
                m_class_template[class_name].first = full_namespace;
                m_class_template[class_name].second.push_back(template_name);
            } else {
                std::stringstream in(split_name_space);
                std::string level_namespace;

                std::shared_ptr<NamespaceMapEntries> sptr;
                auto it = m_childs.find(split_name_space);
                if (it==m_childs.cend()) {
                    sptr = SPtr(new NamespaceMapEntries());
                    m_childs[split_name_space] = sptr;
                } else {
                    sptr=it->second;
                }

                if (! std::getline(in, level_namespace, ':')) {
                    sptr->add("",class_name,template_name,full_namespace);
                } else {
                    if (split_name_space.size()<=level_namespace.size()+2) {
                        sptr->add("",class_name,template_name,full_namespace);
                    } else {
                        std::string next_level = split_name_space.substr(level_namespace.size()+2);
                        sptr->add(next_level,class_name,template_name,full_namespace);
                    }
                }
            }
        }
    };

    static inline bool draw_selection_tree(const char * name, NamespaceMapEntries::SPtr map,core::BaseObjectDescription & arg) {
        if (ImGui::TreeNodeEx(name)) {
            for (auto it=map->m_class_template.cbegin();it!=map->m_class_template.cend();it++) {

                for (unsigned i=0;i<it->second.second.size();i++) {
                    std::string name = it->first;
                    if (it->second.second[i].size())
                        name += std::string("<") + it->second.second[i] + std::string(">");

                    if (ImGui::MenuItem(name.c_str())) {
                        arg.className = it->first;
                        arg.templateName = it->second.second[i];
                        arg.namespaceName = it->second.first;
                        ImGui::TreePop();
                        return true;
                    }
                }
            }


            for (auto it=map->m_childs.begin();it!=map->m_childs.end();it++) {
                bool res = draw_selection_tree(it->first.c_str(),it->second,arg);
                if (res) {
                    ImGui::TreePop();
                    return true;
                }
            }

            ImGui::TreePop();
        }

        return false;
    }

    static inline bool draw_class_template(const std::string & className, const std::string & namespaceName,  const std::vector<std::string> & templateName,core::BaseObjectDescription & arg) {
        if (templateName.size()==1 && templateName[0].empty()) {
            std::string name = className;
//            if (templateName[0].size())
//                name += std::string("<") + templateName[0] + std::string(">");

            if (ImGui::MenuItem(name.c_str())) {
                arg.className = className;
                arg.templateName = "";
                arg.namespaceName = namespaceName;
                return true;
            }
        } else {
            if (ImGui::BeginMenu(className.c_str())) {
                for (unsigned i=0;i<templateName.size();i++) {
                    std::string name = std::string("<") + templateName[i] + std::string(">");
                    if (ImGui::MenuItem(name.c_str())) {
                        arg.className = className;
                        arg.templateName = templateName[i];
                        arg.namespaceName = namespaceName;

                        ImGui::EndMenu();

                        return true;
                    }
                }
                ImGui::EndMenu();
            }
        }

        return false;
    }

    inline std::string to_lower(std::string s) {
        for(char &c : s)
            c = std::tolower(c);
        return s;
    }

    inline bool is_empty_child(const char * name, NamespaceMapEntries::SPtr map,const char * filter) {
        std::string name_space = std::string(name);
        auto n = name_space.find(":");
        if (n!=std::string::npos) name_space = name_space.substr(0,n);

        for (auto it=map->m_class_template.cbegin();it!=map->m_class_template.cend();it++) {
            auto match = to_lower(it->first).find(filter);
            if (match != std::string::npos) return false;
        }

        for (auto it=map->m_childs.begin();it!=map->m_childs.end();it++) {
            if (! is_empty_child(it->first.c_str(),it->second,filter))
                return false;
        }

        return true;
    }

    static inline bool draw_menu_tree(const char * name, NamespaceMapEntries::SPtr map,core::BaseObjectDescription & arg,const char * filter) {
        if (std::string(filter).size() &&
            is_empty_child(name,map,filter)) return false;

        std::string name_space = std::string(name);
        auto n = name_space.find(":");
        if (n!=std::string::npos) name_space = name_space.substr(0,n);

        if (ImGui::BeginMenu(name_space.c_str())) {
            for (auto it=map->m_class_template.cbegin();it!=map->m_class_template.cend();it++) {
                auto match = to_lower(it->first).find(filter);
                if (match == std::string::npos) continue;

                if (draw_class_template(it->first,it->second.first,it->second.second,arg)) {
                    ImGui::EndMenu();
                    return true;
                }
            }

            for (auto it=map->m_childs.begin();it!=map->m_childs.end();it++) {
                bool res = draw_menu_tree(it->first.c_str(),it->second,arg,filter);
                if (res) {
                    ImGui::EndMenu();
                    return true;
                }
            }

            ImGui::EndMenu();
        }

        return false;
    }

}
