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
#include <assist/xml/XMLFactory.h>

namespace assist::visual::imgui {

class XMLInspectorGui : public visual::BaseCustomGUI {
public:

    XMLInspectorGui() {}

    void draw_tree(xml::XMLFactory::SPtr xml) {
        if (xml->getChilds().empty()) {
            ImGui::Text("%s",xml->getTypeName().c_str());
        } else {
            if (ImGui::TreeNodeEx(xml->getTypeName().c_str(),ImGuiTreeNodeFlags_DefaultOpen)) {
                for (auto it=xml->getChilds().cbegin();it!=xml->getChilds().cend();it++) {
                    draw_tree(*it);
                }
                ImGui::TreePop();
            }
        }

    }

    void draw(visual::MainWindow *) {
        for (auto it = xml::XMLFactory::getRoot()->getChilds().cbegin();it!=xml::XMLFactory::getRoot()->getChilds().cend();it++) {
            draw_tree(*it);
        }
    }


};




}

