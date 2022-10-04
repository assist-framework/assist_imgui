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

//static ImFontAtlas* shared_font_atlas = NULL;

void ImGuiMainWindow::draw() {
    ImGui_ImplGlfw_NewFrame();
    ImGui_ImplOpenGL3_NewFrame();

    ImGui::NewFrame();

    imgui_frame();

    ImGui::EndFrame(); // <-- Added


    ImVec4 clear_color = ImVec4(0.125f, 0.125f, 0.125f, 1.00f);
    glClearColor(clear_color.x, clear_color.y, clear_color.z, clear_color.w);

    glClear(GL_COLOR_BUFFER_BIT);

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

bool ImGuiMainWindow::init() {
//    if (shared_font_atlas == NULL) {
//        shared_font_atlas = new ImFontAtlas();
//    }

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
    io.MouseDrawCursor = true;

    return true;
}


}
