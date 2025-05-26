#pragma once

#include <assist/core/model/InternalData.h>
#include <assist/core/internaldata/SaveStatus.h>
#include <assist/visual/imgui.h>

namespace assist::visual {

/// Small Internal to change saving status of data
class VisualSaveStatus : public core::SaveStatus {
public:

    typedef std::shared_ptr<VisualSaveStatus> SPtr;

    virtual void draw(const char *) = 0;

};


/// Small Internal to change saving status of data
class DefaultLoadedSaveStatus : public VisualSaveStatus {
public:

    typedef std::shared_ptr<DefaultLoadedSaveStatus> SPtr;

    DefaultLoadedSaveStatus(unsigned m)
    : m_mode(m) {}

    void draw(const char * name) {
        if (m_mode == 0) ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(255,0,0,255)) ;
        else if (m_mode == 1) ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(0,255,0,255)) ;
        else ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(255,255,255,255)) ;

        if (ImGui::Button(name)) {
            m_mode++;
            if (m_mode>=3) m_mode = 0;
        }


        ImGui::PopStyleColor() ;
    }

    bool save(core::BaseParams * c, std::ostream & os) override {
        if (m_mode == 0) return false;

        if (m_mode == 1) {
            os << c->getValueString();
            return true;
        } else if (m_mode == 2) {
            if (c->getNbModification() == 0) return false;
            std::string value = c->getValueString();
            if (value == c->getDefaultValueString()) return false;

            os << c->getValueString();
            return true;
        }

        return false;
    }

private:
    unsigned m_mode;
};

}
