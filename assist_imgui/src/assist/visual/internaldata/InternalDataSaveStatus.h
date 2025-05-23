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
        else ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(0,255,0,255)) ;

        if (ImGui::Button(name)) {
            m_mode++;
            if (m_mode>=2) m_mode = 0;
        }


        ImGui::PopStyleColor() ;
    }

    bool save(core::BaseParams *, std::istringstream & is) override {
        if (m_mode == 0) return false;


        return false;
    }

private:
    unsigned m_mode;
};

}
