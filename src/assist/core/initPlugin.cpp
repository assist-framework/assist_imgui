#include <assist/core/helper/PluginRepository.h>
#include <imgui.h>
#include <memory>
#include <string.h>
#include <iostream>
#include <assist/core/visual/MainWindow.h>
#include <GLFW/glfw3.h>

namespace assist::core::visual {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
//    glfwMakeContextCurrent(MainWindow::get_gl_main_context());
//    ImGui::CreateContext();
}

}

