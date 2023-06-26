#pragma once

#include <memory>
#include <string>
#include <assist/visual/MainWindow.h>
#include <assist/core/visual/imgui.h>
#include <assist/core/visual/Utils.h>
#include <assist/core/visual/BaseImWindow.h>

namespace assist::visual {

class ImGuiMainWindow : public BaseImWindow {
public:

    ImGuiMainWindow(const char * n)
    : BaseImWindow(n) {}

private:
    ImGui::FileBrowser m_pluginFileDialog;

    void doLoadPlugin();

    void draw_menu_bar();

};


}

