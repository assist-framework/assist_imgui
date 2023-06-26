#include <assist/core/visual/BaseImWindow.h>
#include <assist/core/visual/ImGuiWindow.h>
#include <assist/core/visual/imgui.h>

namespace assist::visual {

static ImFontAtlas s_shared_font_atlas;

ImFontAtlas * BaseImWindow::getGlobalFont() {
    return &s_shared_font_atlas;
}

BaseImWindow::BaseImWindow(const char * n)
: visual::MainWindow(n) {
    m_imguicontext = ImGui::CreateContext(getGlobalFont());
    ImGui::SetCurrentContext(m_imguicontext);

    ImGui::GetIO().IniFilename = NULL;

    m_openFileDialog = ImGui::FileBrowser(ImGuiFileBrowserFlags_EnterNewFilename);
    m_saveAsFileDialog = ImGui::FileBrowser(ImGuiFileBrowserFlags_EnterNewFilename);
}

BaseImWindow::~BaseImWindow() {
    ImGui::DestroyContext(m_imguicontext);
}

}
