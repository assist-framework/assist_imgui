#pragma once

#include <algorithm>
#include <string>
#include <vector>
#include <assist/core/model/Base.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/widget/WidgetFactory.h>

namespace assist::visual {

class WidgetInspector : public BaseCustomGUI {
    struct Source {
        std::string path;
        core::BaseData* data;
    };
public:
    Params<std::string> d_source;

    WidgetInspector():d_source(_init("source", "Scene widget displayed in this inspector")){}

    const char* description() const override {
        return "Display one live scene widget. Use Assist views to arrange several inspectors.";
    }

    void draw(MainWindow*) override {
        std::vector<Source> sources;
        collect(core::RootContext::getRootContext(), "", sources);
        ImGui::PushID(this);
        ImGui::SetNextItemWidth(-FLT_MIN);
        const auto& selected=d_source.getValue();
        if(ImGui::BeginCombo("##widget_source", selected.empty()?"Choose widget":selected.c_str())) {
            m_filter.Draw("##source_filter", -FLT_MIN);
            ImGui::BeginChild("##source_list", ImVec2(0, 300));
            if(ImGui::Selectable("(None)", selected.empty())) {
                d_source.setValue("");
                ImGui::CloseCurrentPopup();
            }
            for(const auto& source:sources) {
                if(!m_filter.PassFilter(source.path.c_str()))continue;
                if(ImGui::Selectable(source.path.c_str(),source.path==d_source.getValue())) {
                    d_source.setValue(source.path);
                    ImGui::CloseCurrentPopup();
                }
            }
            ImGui::EndChild();
            ImGui::EndCombo();
        }

        if(d_source.getValue().empty()) {
            ImGui::TextDisabled("Choose a scene widget above.");
        } else {
            const auto it=std::find_if(sources.begin(),sources.end(),
                [this](const Source& source){return source.path==d_source.getValue();});
            ImGui::Separator();
            if(it==sources.end()) {
                ImGui::TextDisabled("Widget no longer exists in this scene.");
            } else {
                // Changing the selected data must not reuse the previous
                // widget's active controls. No internal panes: the widget
                // receives all space below the selector in its Assist view.
                ImGui::PushID(it->data);
                if(auto* widget=get_widget(it->data))widget->draw();
                else ImGui::TextWrapped("%s",it->data->getValueString().c_str());
                ImGui::PopID();
            }
        }
        ImGui::PopID();
    }
private:
    static void collect(core::ContainerContext* context, const std::string& prefix,
                        std::vector<Source>& out) {
        if(!context)return;
        for(auto* node:context->getNodes()) {
            const std::string path=prefix+"/"+node->getName();
            if(auto* data=dynamic_cast<core::BaseDataNode*>(node))
                out.push_back({path+" / value [data node]",data});
            for(auto* param:node->getParams())
                out.push_back({path+" / "+param->getName()+" [parameter]",param});
            for(auto* input:node->getDataIn())
                out.push_back({path+" / "+input->getName()+" [data input]",input});
            for(auto* output:node->getDataOut())
                out.push_back({path+" / "+output->getName()+" [data output]",output});
            if(auto* child=dynamic_cast<core::ContainerContext*>(node))
                collect(child,path,out);
        }
    }
    ImGuiTextFilter m_filter;
};

}
