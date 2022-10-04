#include <ros2/flow/helper/PluginRepository.h>
#include <imgui.h>

namespace ros2::flow::visual {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    ImGui::CreateContext();
}

}

