#pragma once

#include <assist/visual/custom_gui/MainMenuBar.h>

#include <array>
#include <string>

namespace assist::ast::imgui {

class PluginBrowserMenu : public visual::BaseMenuBar {
public:
    void draw() override;
    void update() override;

private:
    // Loading refreshes the manifest registry. Keep an owned copy so status
    // reporting never refers to an invalidated metadata-map key afterwards.
    bool loadPlugin(std::string plugin);

    bool m_open = false;
    bool m_statusError = false;
    std::string m_selected;
    std::string m_status;
    std::array<char, 128> m_filter{};
};

} // namespace assist::ast::imgui
