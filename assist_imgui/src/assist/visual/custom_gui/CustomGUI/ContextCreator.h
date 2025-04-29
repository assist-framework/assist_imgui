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
#include <assist/visual/custom_gui/CustomGUI/NamespaceMapEntries.h>

namespace assist::visual {

class ContextCreator : public BaseCustomGUI {
public:

    ContextCreator() {
        memset(m_buffer,0,256);
        m_width = 200;
    }

    void show_creator() {
//        if (ImGui::Button("Create")) {
//            ImGui::OpenPopup("Create New Node");
//        }

//        if (ImGui::BeginPopup("Create New Node")) {
            ImGui::InputText("##edit", m_buffer, 256);
            auto filter = to_lower(m_buffer);
            for (auto it=core::ObjectFactory::getFactories().cbegin();it!=core::ObjectFactory::getFactories().cend();it++) {
                const core::ObjectFactory * factory = it->second;

                NamespaceMapEntries<core::ClassEntry>::SPtr parsed = NamespaceMapEntries<core::ClassEntry>::parse(factory->iterator());

                if (auto entry = draw_menu_tree<core::ClassEntry>(factory->getName().c_str(), parsed, filter.c_str())) {
                    core::BaseNode::SPtr node = core::ObjectFactory::create(entry);
                    if (node) {
                        core::Context::getRootContext()->addNode(node);
                        node->init();
                    }
                }
            }

//            ImGui::EndPopup();
//        }
        ImGui::Separator();

        for (auto it = core::Context::getRootContext()->getNodes().cbegin();it!=core::Context::getRootContext()->getNodes().cend();it++) {

            if (ImGui::Selectable((*it)->getName().c_str())) {
                m_node = (*it);
            }
        }
    }

    void show_widget() {
        auto node = m_node.lock();
        if (!node) return;

        ImGui::Text("%s",node->getName().c_str());

        auto it = node->getConnectableIterator();
        while (! it->end()) {
            core::BaseConnectable * c = it->get();
            ImGui::Text("%s",c->getName().c_str());
            it->next();
        }
    }

    void draw(MainWindow *) {
        float width_right = ImGui::GetContentRegionAvail().x-m_width;
        Splitter("##Selection_Context", true, 4.0f, &m_width, &width_right, 200.0f, 100.0f);

        ImGui::BeginChild("SelectionInsight", ImVec2(m_width,0),true);
            show_creator();
        ImGui::EndChild();
        ImGui::SameLine();
        ImGui::BeginChild("WidgetInsight", ImVec2(0,0),true);
            show_widget();
        ImGui::EndChild();
    }

private:
    char m_buffer[256];
    float m_width;
    core::BaseNode::WPtr m_node;
};




}

