#pragma once

#include <assist/core/model/Base.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/core/model/Context.h>
#include <assist/visual/Utils.h>

namespace assist::visual {

template<class CREATOR>
struct NamespaceMapEntries {
public:
    typedef std::shared_ptr<NamespaceMapEntries<CREATOR> > SPtr;

    typedef struct {
        std::string m_template;
        std::shared_ptr<CREATOR> m_creator;
    } EntryInfo;

    static NamespaceMapEntries<CREATOR>::SPtr parse(typename core::FactoryIterator<CREATOR>::SPtr it) {
        NamespaceMapEntries<CREATOR>::SPtr sptr(new NamespaceMapEntries());

        for (;!it->end();it->next()) {
            // core::ClassEntry::SPtr entry = it->get();

            sptr->add(it->getEntry()->getNamespaceName(),
                      it->getEntry()->getClassName(),
                      it->getEntry()->getTemplateName(),
                      it->getEntry(),
                      it->getEntry()->getNamespaceName());
        }

        return sptr;
    }

    //classname --> vec<template...>
    std::map<std::string, std::pair<std::string,std::vector<EntryInfo> > > m_class_template;
    std::map<std::string, std::shared_ptr<NamespaceMapEntries<CREATOR> > > m_childs;

    bool empty() {
        return m_class_template.empty() && m_childs.empty();
    }

private:
    void add(const std::string & split_name_space,const std::string & class_name, const std::string & template_name, std::shared_ptr<CREATOR> creator, const std::string & full_namespace) {
        if (split_name_space.empty()) {
            EntryInfo info;
            info.m_template = template_name;
            info.m_creator = creator;

            m_class_template[class_name].first = full_namespace;
            m_class_template[class_name].second.push_back(info);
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
                sptr->add("",class_name,template_name,creator,full_namespace);
            } else {
                if (split_name_space.size()<=level_namespace.size()+2) {
                    sptr->add("",class_name,template_name,creator,full_namespace);
                } else {
                    std::string next_level = split_name_space.substr(level_namespace.size()+2);
                    sptr->add(next_level,class_name,template_name,creator,full_namespace);
                }
            }
        }
    }
};

template<class CREATOR>
static inline bool draw_selection_tree(const char * name,typename NamespaceMapEntries<CREATOR>::SPtr map,core::BaseObjectDescription & arg) {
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

template<class CREATOR>
static inline std::shared_ptr<CREATOR> draw_class_template(const std::string & className, const std::string & /*namespaceName*/,  const std::vector<typename NamespaceMapEntries<CREATOR>::EntryInfo> & info) {
    if (info.size()==1 && info[0].m_template.empty()) {
        std::string name = className;
//            if (templateName[0].size())
//                name += std::string("<") + templateName[0] + std::string(">");

        if (ImGui::MenuItem(name.c_str())) {
            // arg.className = className;
            // arg.templateName = "";
            // arg.namespaceName = namespaceName;
            return info[0].m_creator;
            // return true;
        }
    } else {
        if (ImGui::BeginMenu(className.c_str())) {
            for (unsigned i=0;i<info.size();i++) {
                std::string name = std::string("<") + info[i].m_template + std::string(">");
                if (ImGui::MenuItem(name.c_str())) {
                    // arg.className = className;
                    // arg.templateName = templateName[i];
                    // arg.namespaceName = namespaceName;

                    ImGui::EndMenu();

                    // return true
                    return info[i].m_creator;
                }
            }
            ImGui::EndMenu();
        }
    }

    return NULL;
}

template<class CREATOR>
inline bool is_empty_child(const char * name,typename NamespaceMapEntries<CREATOR>::SPtr & map,const char * filter) {
    std::string name_space = std::string(name);
    auto n = name_space.find(":");
    if (n!=std::string::npos) name_space = name_space.substr(0,n);

    for (auto it=map->m_class_template.cbegin();it!=map->m_class_template.cend();it++) {
        auto match = to_lower(it->first).find(filter);
        if (match != std::string::npos) return false;
    }

    for (auto it=map->m_childs.begin();it!=map->m_childs.end();it++) {
        typename NamespaceMapEntries<CREATOR>::SPtr child_map = it->second;
        if (! is_empty_child<CREATOR>(it->first.c_str(),child_map,filter))
            return false;
    }

    return true;
}

template<class CREATOR>
static inline std::shared_ptr<CREATOR> draw_menu_tree(const char * name,typename NamespaceMapEntries<CREATOR>::SPtr map,const char * filter) {
    if (map->empty()) return NULL;

    if (std::string(filter).size() &&
        is_empty_child<CREATOR>(name,map,filter)) return NULL;

    std::string name_space = std::string(name);
    auto n = name_space.find(":");
    if (n!=std::string::npos) name_space = name_space.substr(0,n);

    if (ImGui::BeginMenu(name_space.c_str())) {
        for (auto it=map->m_class_template.cbegin();it!=map->m_class_template.cend();it++) {
            auto match = to_lower(it->first).find(filter);
            if (match == std::string::npos) continue;

            if (auto res = draw_class_template<CREATOR>(it->first,it->second.first,it->second.second)) {
                ImGui::EndMenu();
                return res;
            }
        }

        for (auto it=map->m_childs.begin();it!=map->m_childs.end();it++) {
            if (auto res = draw_menu_tree<CREATOR>(it->first.c_str(),it->second,filter)) {
                ImGui::EndMenu();
                return res;
            }
        }

        ImGui::EndMenu();
    }

    return NULL;
}

}
