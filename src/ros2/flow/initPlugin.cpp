#include <ros2/flow/helper/PluginRepository.h>
#include <imgui.h>
#include <memory>
#include <string.h>
#include <iostream>

namespace ros2::flow::visual {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    ImGui::CreateContext();
}

}

