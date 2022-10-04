#pragma once

#include <memory>
#include <ros2/flow/visual/MainWindow.h>

namespace ros2::flow::visual {

class ImGuiMainWindow : public MainWindow {
public:

    virtual void draw() override;

    virtual bool init() override;

    virtual void imgui_frame() = 0;

};

}

