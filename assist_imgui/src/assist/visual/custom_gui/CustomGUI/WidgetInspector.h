#pragma once

#include <memory>

#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <utility>

#include <assist/core/model/Base.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/Utils.h>

#include <assist/visual/widget/WidgetFactory.h>
#include <assist/core/helper/BackTrace.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>

namespace assist::visual {

class WidgetInspector : public BaseCustomGUI {
public:

    typedef struct {
        std::string m_name;
        std::string m_owner_name;
        std::string m_type;
        float m_height,m_bottom_height;
        bool m_show;
        size_t m_owner_id;
        core::BaseDataContainer::WPtr m_data;
        BaseWidgetData::SPtr m_widget;
    } WidgetInspectorInfo;

    WidgetInspector() {
//        m_buf.resize(256);
        memset(m_buf,0,256);
        m_open_popup = false;
        m_menu_displayed = false;
    }

    virtual void draw(MainWindow *) override{
        if (ImGui::Button("Add")) {
            m_open_popup = true;
            m_menu_displayed= true;
        }

//            strncpy(m_buf.data(),data->getPath().c_str(),m_buf.size());
//        ImGui::SameLine();


        if (m_open_popup) {
            ImGui::OpenPopup("AddWidget");
        }

        m_open_popup = false;

        if (m_menu_displayed && ImGui::BeginPopup("AddWidget")) {
            ImGui::InputText("Filter", m_buf, 256, ImGuiInputTextFlags_EnterReturnsTrue);
            auto filter = to_lower(m_buf);

#if 0
            for (auto it=core::Context::getRootContext()->getNodes().cbegin(); it != core::Context::getRootContext()->getNodes().cend(); it++) {
                auto dn = (*it);
                std::string name = dn->getClassName() + "::" + dn->getName();
                if (!filter.empty()) {
                    auto match = to_lower(name).find(filter);
                    if (match == std::string::npos) continue;
                }

                if (ImGui::BeginMenu(name.c_str())) {
                    auto widget = visual::MenuNodeFactory::draw_as_tree(*it);
                    if (widget != NULL) {
                        WidgetInspectorInfo info;
                        info.m_data = dn;
                        info.m_name = "Value";
                        info.m_owner_name = name;
                        info.m_type = "DataValue";
                        info.m_owner_id = dn->getId();
                        info.m_height = 100;
                        info.m_show = true;
                        info.m_widget = widget;
                        m_widgets.push_back(info);
                    }

                    ImGui::EndMenu();
                }
            }
#else
            for (auto it = core::Context::getRootContext()->getDatas().cbegin(); it != core::Context::getRootContext()->getDatas().cend(); it++) {
                auto dn = (*it);
                std::string name = "Data<" + dn->getClassName() + ">::" + dn->getName();
                if (!filter.empty()) {
                    auto match = to_lower(name).find(filter);
                    if (match == std::string::npos) continue;
                }

                if (ImGui::BeginMenu(name.c_str())) {
//                    drawSelectedNode(tn,m_widget_node,m_widget_draw);

                    if (ImGui::MenuItem("Value")) {
                        auto widget = WidgetFactory::getFactory()->create(dn);
                        if (widget == NULL) continue;

                        WidgetInspectorInfo info;
                        info.m_data = dn;
                        info.m_name = "Value";
                        info.m_owner_name = name;
                        info.m_type = "DataValue";
                        info.m_owner_id = dn->getId();
                        info.m_height = 100;
                        info.m_show = true;
                        info.m_widget = std::shared_ptr<WidgetData>(widget);
                        m_widgets.push_back(info);
                    }

                    for (auto itp = dn->getParams().cbegin(); itp != dn->getParams().cend();  itp++) {
                        if (ImGui::MenuItem((*itp)->getName().c_str())) {
                            auto widget = WidgetFactory::getFactory()->create(dn);
                            if (widget == NULL) continue;

                            WidgetInspectorInfo info;
                            info.m_data = *itp;
                            info.m_name = (*itp)->getName();
                            info.m_owner_name = name;
                            info.m_type = "DataParam";
                            info.m_owner_id = dn->getId();
                            info.m_height = 100;
                            info.m_show = true;
                            info.m_widget = std::shared_ptr<WidgetData>(widget);
                            m_widgets.push_back(info);
                        }
                    }

                    ImGui::EndMenu();
                }

            }

            for (auto it = core::Context::getRootContext()->getTasks().cbegin(); it != core::Context::getRootContext()->getTasks().cend(); it++) {
                core::TaskNode::SPtr tn = (*it);
                std::string name = tn->getClassName() + "::" + tn->getName();
                if (!filter.empty()) {
                    auto match = to_lower(name).find(filter);
                    if (match == std::string::npos) continue;
                }

                if (ImGui::BeginMenu(name.c_str())) {
//                    drawSelectedNode(tn,m_widget_node,m_widget_draw);

                    for (auto itp = tn->getParams().cbegin(); itp != tn->getParams().cend();  itp++) {
                        if (ImGui::MenuItem((*itp)->getName().c_str())) {
                            auto widget = WidgetFactory::getFactory()->create(*itp);
                            if (widget == NULL) continue;

                            WidgetInspectorInfo info;
                            info.m_data = *itp;
                            info.m_name = (*itp)->getName();
                            info.m_owner_name = name;
                            info.m_type = "TaskParam";
                            info.m_owner_id = tn->getId();
                            info.m_height = 100;
                            info.m_show = true;
                            info.m_widget = std::shared_ptr<WidgetData>(widget);
                            m_widgets.push_back(info);
                        }
                    }

//                    for (auto itp = tn->getOutputData().cbegin(); itp != tn->getOutputData().cend();  itp++) {
//                        if (ImGui::MenuItem((*itp)->getName().c_str())) {
//                            auto widget = WidgetFactory::getFactory()->create(*itp);
//                            if (widget == NULL) continue;

//                            WidgetInspectorInfo info;
//                            info.m_data = *itp;
//                            info.m_name = (*itp)->getName();
//                            info.m_owner_name = name;
//                            info.m_type = "TaskData";
//                            info.m_owner_id = tn->getId();
//                            info.m_height = 100;
//                            info.m_show = true;
//                            info.m_widget = std::shared_ptr<WidgetData>(widget);
//                            m_widgets.push_back(info);
//                        }
//                    }

                    ImGui::EndMenu();
                }
            }
#endif

            ImGui::EndPopup();
        } else m_menu_displayed = false;


        float total_height = 0.0;
        for (unsigned i=0;i<m_widgets.size();i++) {
            total_height += m_widgets[i].m_height;
        }

        total_height = std::max(ImGui::GetContentRegionAvail().y-10,total_height);

        ImGuiID myid((long) this);
        ImGui::BeginChild(myid, ImVec2(0,total_height+10*m_widgets.size()), false);

        draw_internal_widgets(total_height);

        ImGui::EndChild();
    }

    inline void draw_internal_widgets(float total_height) {
        if (m_widgets.empty()) return;

        std::vector<unsigned> to_delete;

        for (unsigned i=0;i<m_widgets.size();i++) {
            if (i != m_widgets.size()-1) {
                Splitter("##Selection_Splitter", false, 4.0f, &m_widgets[i].m_height, &m_widgets[i].m_bottom_height, 30.0f, 30.0f);
                m_widgets[i].m_bottom_height=ImGui::GetContentRegionAvail().y - m_widgets[i].m_height - 10;
                total_height -= m_widgets[i].m_height;
            }

            ImVec2 size_widget;
            if (i != m_widgets.size()-1) size_widget=ImVec2(0,m_widgets[i].m_height);
            else size_widget=ImVec2(0,0);

            ImGuiID id((long) m_widgets.data()+i);
            ImGui::BeginChild(id, size_widget, true, ImGuiWindowFlags_NoScrollbar);
                std::string fullname = m_widgets[i].m_owner_name + "::" + m_widgets[i].m_name;
                ImGui::Text("%s",fullname.c_str());
                ImGui::SameLine();
                ImGui::Checkbox("##show",&m_widgets[i].m_show);
                ImGui::SameLine();
                if (ImGui::Button("x")) to_delete.push_back(i);

                if (i != m_widgets.size()-1){
                    ImGui::SameLine();
                    if (ImGui::Button("^")) m_widgets[i].m_height = 30;
                }

                if (ImGui::GetContentRegionAvail().y>10 && m_widgets[i].m_show) {
                    m_widgets[i].m_widget->draw_widget(ImGui::GetContentRegionAvail().x,ImGui::GetContentRegionAvail().y);
                }

            ImGui::EndChild();

            if (i != m_widgets.size()-1) {
                ImGui::BeginChild("##NEXTWIDGET", ImVec2(0,total_height), false, ImGuiWindowFlags_NoScrollbar);
            }
        }

        for (unsigned i=0;i<m_widgets.size()-1;i++) ImGui::EndChild();

        for (int i=to_delete.size()-1;i>=0;i--) {
            m_widgets.erase(m_widgets.begin()+to_delete[i]);
        }
    }

    virtual void loadFromXml(core::helper::TreeElement::SPtr loadedInternalData) override {
        BaseCustomGUI::loadFromXml(loadedInternalData);

        for (unsigned i=0;i<loadedInternalData->childs().size();i++) {
            core::helper::TreeElement::SPtr widget = loadedInternalData->childs()[i];

            size_t id;
            if (! widget->Attribute("owner")) {
                std::cerr << "Cannot find attribute 'owner' in Widget " << std::endl;
                continue;
            } else {
                std::stringstream ss(widget->Attribute("owner"));
                ss >> id;
            }

            if (! widget->Attribute("name")) {
                std::cerr << "Cannot find attribute 'name' in Widget " << std::endl;
                continue;
            }
            std::string name(widget->Attribute("name"));

            float height = 100;
            if (widget->Attribute("height")) {
                std::stringstream ss(widget->Attribute("height"));
                ss >> height;
            }

            bool show = true;
            if (widget->Attribute("show")) {
                std::stringstream ss(widget->Attribute("show"));
                ss >> show;
            }

            if (widget->Value() == "TaskParam") {
                auto taskNode = core::Context::getRootContext()->getTask(id).lock();
                if (taskNode == NULL) {
                    std::cerr << "Cannot find task with ID " << id << std::endl;
                    continue;
                }
                auto p = taskNode->getParam(name).lock();
                if (p == NULL) {
                    std::cerr << "Cannot find task param with name " << name << std::endl;
                    continue;
                }
                WidgetInspectorInfo info;
                info.m_data = p;
                info.m_name = name;
                info.m_owner_name = taskNode->getName();
                info.m_type = "TaskParam";
                info.m_owner_id = id;
                info.m_height = height;
                info.m_show = show;
                info.m_widget = std::shared_ptr<WidgetData>(WidgetFactory::getFactory()->create(p));
                m_widgets.push_back(info);
            } else if (widget->Value() == "TaskData") {
                auto taskNode = core::Context::getRootContext()->getTask(id).lock();
                if (taskNode == NULL) {
                    std::cerr << "Cannot find task with ID " << id << std::endl;
                    continue;
                }
                auto p = taskNode->getParam(name).lock();
                if (p == NULL) {
                    std::cerr << "Cannot find task param with name " << name << std::endl;
                    continue;
                }
                WidgetInspectorInfo info;
                info.m_data = p;
                info.m_name = name;
                info.m_owner_name = taskNode->getName();
                info.m_type = "TaskData";
                info.m_owner_id = id;
                info.m_height = height;
                info.m_show = show;
                info.m_widget = std::shared_ptr<WidgetData>(WidgetFactory::getFactory()->create(p));
                m_widgets.push_back(info);
            } else if (widget->Value() == "DataValue") {
                auto dataNode = core::Context::getRootContext()->getData(id).lock();
                if (dataNode == NULL) {
                    std::cerr << "Cannot find task with ID " << id << std::endl;
                    continue;
                }
                WidgetInspectorInfo info;
                info.m_data = dataNode;
                info.m_name = name;
                info.m_owner_name = dataNode->getName();
                info.m_type = "DataValue";
                info.m_owner_id = id;
                info.m_height = height;
                info.m_show = show;
                info.m_widget = std::shared_ptr<WidgetData>(WidgetFactory::getFactory()->create(dataNode));
                m_widgets.push_back(info);
            } else if (widget->Value() == "DataParam") {
                auto dataNode = core::Context::getRootContext()->getData(id).lock();
                if (dataNode == NULL) {
                    std::cerr << "Cannot find task with ID " << id << std::endl;
                    continue;
                }
                auto p = dataNode->getParam(name).lock();
                if (p == NULL) {
                    std::cerr << "Cannot find task param with name " << name << std::endl;
                    continue;
                }

                WidgetInspectorInfo info;
                info.m_data = p;
                info.m_name = name;
                info.m_owner_name = dataNode->getName();
                info.m_type = "DataParam";
                info.m_owner_id = id;
                info.m_height = height;
                info.m_show = show;
                info.m_widget = std::shared_ptr<WidgetData>(WidgetFactory::getFactory()->create(p));
                m_widgets.push_back(info);
            } else {
                std::cerr << "Cannot load widget with value " << widget->Value() << std::endl;
            }
        }
    }

    virtual void saveToXml(core::helper::TreeElement::SPtr currXmlElem) override {
        BaseCustomGUI::saveToXml(currXmlElem);

        for (unsigned i=0;i<m_widgets.size();i++) {
            core::helper::TreeElement::SPtr widget = core::helper::TreeElement::create(m_widgets[i].m_type);
            widget->setAttribute("height",m_widgets[i].m_height);
            widget->setAttribute("owner",m_widgets[i].m_owner_id);
            widget->setAttribute("name",m_widgets[i].m_name);
            widget->setAttribute("show",m_widgets[i].m_show);
            currXmlElem->insertEndChild(widget);
        }

    }

private:
    char m_buf[256];
    std::vector<WidgetInspectorInfo> m_widgets;
    bool m_open_popup,m_menu_displayed;
};




}

