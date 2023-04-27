#include <GL/glew.h>

#include <assist/core/visual/ImExternalWindow.h>
#include <assist/core/visual/ImGuiWindow.h>
#include <assist/core/visual/imgui.h>

namespace assist::visual {

BaseImExternalMainWindow::BaseImExternalMainWindow(const char * name)
: visual::MainWindow(name) {
    m_imguicontext = ImGui::CreateContext(ImGuiMainWindow::getGlobalFont());
    ImGui::SetCurrentContext(m_imguicontext);

    ImGui::GetIO().IniFilename = NULL;
}

BaseImExternalMainWindow::~BaseImExternalMainWindow() {
    ImGui::DestroyContext(m_imguicontext);
}

void BaseImExternalMainWindow::draw() {
    ImGui::SetCurrentContext(m_imguicontext);

    ImGui_ImplGlfw_NewFrame();
    ImGui_ImplOpenGL3_NewFrame();

    ImGui::NewFrame();

//    ImGuiIO& io = ImGui::GetIO();
//    io.MouseDrawCursor = false;

    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(m_imguicontext->IO.DisplaySize);
    ImGui::Begin("Content", nullptr,
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoBringToFrontOnFocus);

    internal_draw();

    ImGui::End();

    ImGui::EndFrame(); // <-- Added

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

}

bool BaseImExternalMainWindow::init() {
    ImGui::SetCurrentContext(m_imguicontext);

    // Setup ImGui binding
    if ( !ImGui_ImplGlfw_InitForOpenGL(m_window, true)) {
        std::cerr << "cannot ImGui_ImplGlfw_InitForOpenGL" << std::endl;
        return false;
    }

    const char* glsl_version = "#version 130";
    if (! ImGui_ImplOpenGL3_Init(glsl_version)) {
        std::cerr << "cannot ImGui_ImplOpenGL3_Init" << std::endl;
        return false;
    }

    ImGuiIO& io = ImGui::GetIO();
    io.MouseDrawCursor = false;

    return internal_init();
}


ImExternalMainWindow::ImExternalMainWindow(FlowView * fw, BaseCustomGUI * f)
: BaseImExternalMainWindow(f->getName().c_str())
, m_frame(f)
, m_flow_view(fw) {}


}
