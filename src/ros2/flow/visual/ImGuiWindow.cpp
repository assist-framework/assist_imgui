#include <GL/glew.h>

#include <ros2/flow/visual/ImGuiWindow.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#define IMGUI_DEFINE_MATH_OPERATORS
#include <imgui_internal.h>

namespace ros2::flow::visual {

static ImFontAtlas* s_shared_font_atlas = NULL;

ImGuiMainWindow::ImGuiMainWindow(WindowFrame * f)
: m_frame(f) {
    if (s_shared_font_atlas==NULL) {
        s_shared_font_atlas = new ImFontAtlas();
    }

    m_imguicontext = ImGui::CreateContext(s_shared_font_atlas);
    ImGui::SetCurrentContext(m_imguicontext);
}

ImGuiMainWindow::~ImGuiMainWindow() {
    ImGui::DestroyContext(m_imguicontext);
    delete m_frame;
}

void ImGuiMainWindow::draw() {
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

        m_frame->imgui_frame(this);

    ImGui::End();

    ImGui::EndFrame(); // <-- Added

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

bool ImGuiMainWindow::init() {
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

    return true;
}


}
