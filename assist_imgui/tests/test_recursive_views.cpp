#include <assist/visual/window/ImguiWindow.h>
#include <imgui_internal.h>
#include <cassert>
#include <iostream>

using namespace assist::visual;

struct TestGui : BaseCustomGUI {
    int calls = 0;
    ImVec2 position, size;
    void draw(MainWindow*) override {
        ++calls;
        position = ImGui::GetWindowPos();
        size = ImGui::GetWindowSize();
        ImGui::TextUnformatted(getName().c_str());
    }
};

int main() {
    ImguiWindow window;
    window.createContext();
    auto& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(1000, 800);
    io.DeltaTime = 1.0f / 60;
    unsigned char* pixels;
    int width, height;
    io.Fonts->GetTexDataAsRGBA32(&pixels, &width, &height);
    auto* container = assist::core::RootContext::getRootContext()->internalData().get_or_create<CustomGuiContainer>();
    auto* a = container->createCustomGUI<TestGui>();
    auto* b = container->createCustomGUI<TestGui>();
    auto* c = container->createCustomGUI<TestGui>();
    a->setName("OpenGL"); b->setName("Node Editor"); c->setName("Auxiliary mesh");
    for (auto* gui : {a, b, c}) gui->setWindowId(window.getId());
    ImVec2 splitButtons;
    const auto frame = [&] {
        a->calls = b->calls = c->calls = 0;
        ImGui::NewFrame();
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(io.DisplaySize);
        ImGui::Begin("Split smoke", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize);
        splitButtons = ImGui::GetCursorScreenPos();
        MenuBar::draw_split_view_button(&window);
        window.draw_window();
        ImGui::End();
        ImGui::Render();
    };
    window.selectTab(a->getName()); frame(); frame();
    window.selectTab(b->getName()); frame(); frame();
    window.selectTab(a->getName()); frame(); frame();
    assert(!window.viewSplitEnabled());
    window.splitViewPane(0, true);
    assert(window.viewPaneName(0) == a->getName());
    assert(window.viewPaneName(1).empty());
    window.selectViewPane(1, b->getName());
    window.splitViewPane(1, false);
    assert(window.viewPaneCount() == 3);
    assert(window.viewPaneName(2).empty());
    window.selectViewPane(2, c->getName());
    frame(); frame();
    assert(a->calls == 1 && b->calls == 1 && c->calls == 1);
    assert(a->position.x < b->position.x);
    assert(b->position.x == c->position.x);
    assert(b->position.y < c->position.y);
    assert(a->size.y > b->size.y);
    auto* tabBar = ImGui::GetCurrentContext()->TabBars.GetByKey(
        ImGui::FindWindowByName("Split smoke")->GetID("MainTabBar"));
    assert(tabBar && tabBar->CurrFrameVisible < ImGui::GetFrameCount());

    // Click a GUI: subsequent toolbar actions must split that pane only.
    const ImVec2 point = a->position + ImVec2(30, 30);
    io.AddMousePosEvent(point.x, point.y); frame();
    io.AddMouseButtonEvent(0, true); frame();
    io.AddMouseButtonEvent(0, false); frame();
    assert(window.activeViewPane() == 0);
    // Use the top/bottom toolbar button, not the public layout API.
    io.AddMousePosEvent(splitButtons.x + 38, splitButtons.y + 10); frame();
    const auto previewVertices = ImGui::GetForegroundDrawList()->VtxBuffer.Size;
    assert(previewVertices > 8); // active border plus split preview
    for (const auto& vertex : ImGui::GetForegroundDrawList()->VtxBuffer)
        assert(vertex.col != IM_COL32(45, 160, 210, 55)); // no filled preview
    io.AddMouseButtonEvent(0, true); frame();
    io.AddMouseButtonEvent(0, false); frame();
    assert(window.viewPaneCount() == 4);
    assert(window.viewPaneName(0) == a->getName());
    assert(window.viewPaneName(2) == b->getName());
    assert(window.viewSplitLayout().find("X(0.5,Y(") != std::string::npos);

    // Drag both separator orientations; only their associated branch resizes.
    const auto drag = [&](ImVec2 from, ImVec2 to) {
        io.AddMousePosEvent(from.x, from.y); frame();
        io.AddMouseButtonEvent(0, true); frame();
        io.AddMousePosEvent(to.x, to.y); frame();
        io.AddMouseButtonEvent(0, false); frame(); frame();
    };
    const float oldWidth = a->size.x;
    const ImVec2 rootSeparator((a->position.x + a->size.x + b->position.x) * 0.5f, b->position.y + 30);
    drag(rootSeparator, rootSeparator + ImVec2(60, 0));
    assert(a->size.x > oldWidth + 40);
    const float oldHeight = b->size.y;
    const ImVec2 rightSeparator(b->position.x + 30, (b->position.y + b->size.y + c->position.y) * 0.5f);
    drag(rightSeparator, rightSeparator + ImVec2(0, 50));
    assert(b->size.y > oldHeight + 30);

    const auto layout = window.viewSplitLayout();
    const auto panes = window.viewSplitPanes();
    ImguiWindow restored;
    restored.setViewSplitEnabled(true);
    restored.setViewSplitLayout(layout);
    restored.setViewSplitPanes(panes);
    assert(restored.viewSplitLayout() == layout);
    assert(restored.viewSplitPanes() == panes);
    restored.close_window();

    window.removeViewPane(1); frame();
    assert(window.viewPaneCount() == 3);
    // Selecting an already displayed GUI swaps slots, never draws it twice.
    window.selectViewPane(0, c->getName()); frame(); frame();
    assert(a->calls == 1 && b->calls == 1 && c->calls == 1);
    window.removeViewPane(0);
    window.removeViewPane(0);
    assert(!window.viewSplitEnabled());
    assert(window.viewPaneCount() == 1);
    for (auto* gui : {a, b, c}) assert(gui->getWindowId() == window.getId());
    frame(); frame();
    assert(a->calls + b->calls + c->calls == 1);
    assert(tabBar->CurrFrameVisible == ImGui::GetFrameCount());
    // Right-click removes only the active pane, preserving the other panes and GUIs.
    for (const float offset : {10.0f, 38.0f}) {
        window.selectTab(a->getName()); frame(); frame();
        window.splitViewPane(0, true);
        window.selectViewPane(1, b->getName());
        window.splitViewPane(1, false);
        window.selectViewPane(2, c->getName());
        window.selectViewPane(1, b->getName());
        frame(); frame();
        io.AddMousePosEvent(splitButtons.x + offset, splitButtons.y + 10); frame();
        io.AddMouseButtonEvent(ImGuiMouseButton_Right, true); frame();
        io.AddMouseButtonEvent(ImGuiMouseButton_Right, false); frame(); frame();
        assert(window.viewSplitEnabled());
        assert(window.viewPaneCount() == 2);
        assert(window.viewPaneName(0) == a->getName());
        assert(window.viewPaneName(1) == c->getName());
        for (auto* gui : {a, b, c}) assert(gui->getWindowId() == window.getId());
        io.AddMouseButtonEvent(ImGuiMouseButton_Right, true); frame();
        io.AddMouseButtonEvent(ImGuiMouseButton_Right, false); frame(); frame();
        assert(!window.viewSplitEnabled());
        assert(window.viewPaneName(0) == a->getName());
    }
    const auto guiCount = container->getCustomGui().size();
    const auto clickHome = [&] {
        io.AddMousePosEvent(splitButtons.x + 2 * (20 + ImGui::GetStyle().ItemSpacing.x) + 10,
                            splitButtons.y + 10); frame();
        io.AddMouseButtonEvent(0, true); frame();
        io.AddMouseButtonEvent(0, false); frame(); frame();
    };
    window.splitViewPane(0, true);
    window.selectViewPane(1, b->getName()); frame(); frame();
    clickHome();
    assert(window.viewPaneName(0) == a->getName());
    assert(window.viewPaneName(1).empty());
    assert(container->getCustomGui().size() == guiCount);
    assert(b->getWindowId() == window.getId());
    window.removeViewPane(1); frame(); frame();
    clickHome();
    auto* context = container->createCustomGUI("CustomGuiContext");
    assert(window.viewPaneName(0) == context->getName());
    assert(a->getWindowId() == window.getId());
    window.close_window();
    std::cout << "Recursive view rendering, toolbar, focus, previews, GUI swaps and persistence passed\n";
}
