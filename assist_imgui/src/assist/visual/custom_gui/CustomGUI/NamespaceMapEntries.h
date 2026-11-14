#pragma once

#include <assist/core/model/Base.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/core/model/Context.h>
#include <assist/visual/Utils.h>

namespace assist::visual {

// Retain the screen bounds of displayed leaf items, so a mouse press can
// recover a selection if ImGui closes a popup before dispatching MenuItem.
template<class ENTRY>
struct MenuLeafHit {
    ENTRY* entry = nullptr;
    ImVec2 min{};
    ImVec2 max{};
};

template<class ENTRY>
inline ENTRY* menuLeafAt(const std::vector<MenuLeafHit<ENTRY>>& leaves,
                         const ImVec2& mouseScreen) {
    for (auto it = leaves.rbegin(); it != leaves.rend(); ++it)
        if (it->entry
            && mouseScreen.x >= it->min.x && mouseScreen.x < it->max.x
            && mouseScreen.y >= it->min.y && mouseScreen.y < it->max.y)
            return it->entry;
    return nullptr;
}

template<class ENTRY>
struct NamespaceMapEntries {
public:
    typedef std::shared_ptr<NamespaceMapEntries<ENTRY> > SPtr;

    typedef struct {
        std::string m_template;
        ENTRY * m_entry;
    } EntryInfo;

    template<class ENTRY_CONTAINER>
    static inline NamespaceMapEntries<ENTRY>::SPtr parse(const ENTRY_CONTAINER & iterable) {
        NamespaceMapEntries<ENTRY>::SPtr sptr(new NamespaceMapEntries());

        for (auto it=iterable.begin();it!=iterable.end();++it) {
            auto entry = *it;

            sptr->add(entry->getNamespaceName(),
                      entry->getClassName(),
                      entry->getTemplateName(),
                      entry,
                      entry->getNamespaceName());
        }

        return sptr;
    }

    //classname --> vec<template...>
    std::map<std::string, std::pair<std::string,std::vector<EntryInfo> > > m_class_template;
    std::map<std::string, std::shared_ptr<NamespaceMapEntries<ENTRY> > > m_childs;

    bool empty() {
        return m_class_template.empty() && m_childs.empty();
    }

private:
    void add(const std::string & split_name_space,const std::string & class_name, const std::string & template_name, ENTRY * entry, const std::string & full_namespace) {
        if (split_name_space.empty()) {
            EntryInfo info;
            info.m_template = template_name;
            info.m_entry = entry;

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
                sptr->add("",class_name,template_name,entry,full_namespace);
            } else {
                if (split_name_space.size()<=level_namespace.size()+2) {
                    sptr->add("",class_name,template_name,entry,full_namespace);
                } else {
                    std::string next_level = split_name_space.substr(level_namespace.size()+2);
                    sptr->add(next_level,class_name,template_name,entry,full_namespace);
                }
            }
        }
    }
};

template<class ENTRY>
static inline bool draw_selection_tree(const char * name,typename NamespaceMapEntries<ENTRY>::SPtr map,core::BaseObjectDescription & arg) {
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

template<class ENTRY>
static inline ENTRY * draw_class_template(const std::string & className, const std::string & /*namespaceName*/,  const std::vector<typename NamespaceMapEntries<ENTRY>::EntryInfo> & info, std::vector<MenuLeafHit<ENTRY>>* visibleLeaves = nullptr) {
    if (info.size()==1 && info[0].m_template.empty()) {
        std::string name = className;
//            if (templateName[0].size())
//                name += std::string("<") + templateName[0] + std::string(">");

        const bool activated = ImGui::MenuItem(name.c_str());
        if (visibleLeaves && ImGui::IsItemVisible())
            visibleLeaves->push_back({info[0].m_entry, ImGui::GetItemRectMin(), ImGui::GetItemRectMax()});
        if (activated) {
            // arg.className = className;
            // arg.templateName = "";
            // arg.namespaceName = namespaceName;
            return info[0].m_entry;
            // return true;
        }
    } else {
        if (ImGui::BeginMenu(className.c_str())) {
            for (unsigned i=0;i<info.size();i++) {
                std::string name = std::string("<") + info[i].m_template + std::string(">");
                const bool activated = ImGui::MenuItem(name.c_str());
                if (visibleLeaves && ImGui::IsItemVisible())
                    visibleLeaves->push_back({info[i].m_entry, ImGui::GetItemRectMin(), ImGui::GetItemRectMax()});
                if (activated) {
                    // arg.className = className;
                    // arg.templateName = templateName[i];
                    // arg.namespaceName = namespaceName;

                    ImGui::EndMenu();

                    // return true
                    return info[i].m_entry;
                }
            }
            ImGui::EndMenu();
        }
    }

    return NULL;
}

template<class ENTRY>
inline bool is_empty_child(const char * name,typename NamespaceMapEntries<ENTRY>::SPtr & map,const char * filter) {
    std::string name_space = std::string(name);
    auto n = name_space.find(":");
    if (n!=std::string::npos) name_space = name_space.substr(0,n);

    for (auto it=map->m_class_template.cbegin();it!=map->m_class_template.cend();it++) {
        auto match = to_lower(it->first).find(filter);
        if (match != std::string::npos) return false;
    }

    for (auto it=map->m_childs.begin();it!=map->m_childs.end();it++) {
        typename NamespaceMapEntries<ENTRY>::SPtr child_map = it->second;
        if (! is_empty_child<ENTRY>(it->first.c_str(),child_map,filter))
            return false;
    }

    return true;
}

template<class ENTRY>
static inline ENTRY * draw_menu_tree(const char * name,
                                     typename NamespaceMapEntries<ENTRY>::SPtr map,
                                     const char * filter,
                                     std::vector<MenuLeafHit<ENTRY>>* visibleLeaves = nullptr);

template<class ENTRY>
static inline ENTRY * draw_menu_tree_contents(typename NamespaceMapEntries<ENTRY>::SPtr map,
                                               const char * filter,
                                               std::vector<MenuLeafHit<ENTRY>>* visibleLeaves = nullptr) {
    if (!map || map->empty()) return NULL;

    for (auto it=map->m_class_template.cbegin();it!=map->m_class_template.cend();it++) {
        auto match = to_lower(it->first).find(filter);
        if (match == std::string::npos) continue;

        if (auto res = draw_class_template<ENTRY>(it->first,it->second.first,it->second.second,visibleLeaves))
            return res;
    }

    for (auto it=map->m_childs.begin();it!=map->m_childs.end();it++) {
        if (auto res = draw_menu_tree<ENTRY>(it->first.c_str(),it->second,filter,visibleLeaves))
            return res;
    }

    return NULL;
}

template<class ENTRY>
static inline ENTRY * draw_menu_tree(const char * name,typename NamespaceMapEntries<ENTRY>::SPtr map,const char * filter, std::vector<MenuLeafHit<ENTRY>>* visibleLeaves) {
    if (map->empty()) return NULL;

    if (std::string(filter).size() &&
        is_empty_child<ENTRY>(name,map,filter)) return NULL;

    std::string name_space = std::string(name);
    auto n = name_space.find(":");
    if (n!=std::string::npos) name_space = name_space.substr(0,n);

    if (ImGui::BeginMenu(name_space.c_str())) {
        if (auto res = draw_menu_tree_contents<ENTRY>(map, filter, visibleLeaves)) {
            ImGui::EndMenu();
            return res;
        }

        ImGui::EndMenu();
    }

    return NULL;
}

}
