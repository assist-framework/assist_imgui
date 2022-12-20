#pragma once

#include <memory>
#include <ros2/flow/visual/MainWindow.h>

class ImGuiContext;

namespace ros2::flow::visual {

class ImGuiMainWindow : public MainWindow {
public:

    class WindowFrame {
    public:

        virtual ~WindowFrame() {}

        virtual void imgui_frame(ImGuiMainWindow *) = 0;
    };

    ImGuiMainWindow(WindowFrame * f);

    virtual ~ImGuiMainWindow();

    virtual void draw() override;

    virtual bool init() override;

private:
    ImGuiContext* m_imguicontext;
    WindowFrame * m_frame;
};


class GuiInternalData : public InternalDataWithParams
{
public:
	GuiInternalData() = default;
	virtual ~GuiInternalData() = default;

	virtual void draw(Context*) = 0;
};

}

