#include <assist/visual/custom_gui/CustomGUI/WidgetInspector.h>
#include <assist/visual/window/ImguiWindow.h>
#include <assist/core/model/nodes/DataNode.h>
#include <cassert>
#include <iostream>

using namespace assist;
using namespace assist::visual;

struct CountWidget : BaseWidget {
    int calls=0;
    ImVec2 size;
    void draw(float width,float height) override {
        ++calls;
        size=ImVec2(width,height);
        ImGui::TextUnformatted("Live test widget");
    }
};

int main() {
    ImguiWindow window;
    window.createContext();
    auto& io=ImGui::GetIO();
    io.IniFilename=nullptr;
    io.DisplaySize=ImVec2(1000,800);
    io.DeltaTime=1.0f/60;
    unsigned char* pixels;
    int width,height;
    io.Fonts->GetTexDataAsRGBA32(&pixels,&width,&height);
    auto* root=core::RootContext::getRootContext();
    auto first=std::make_shared<core::DataNode<int>>();
    auto second=std::make_shared<core::DataNode<int>>();
    first->setName("First");second->setName("Second");
    root->storeNodeSPtr(first);root->storeNodeSPtr(second);
    auto* firstWidget=new CountWidget;
    auto* secondWidget=new CountWidget;
    first->internalData().set<BaseWidget>(firstWidget);
    second->internalData().set<BaseWidget>(secondWidget);
    auto* container=root->internalData().get_or_create<CustomGuiContainer>();
    auto* a=container->createCustomGUI<WidgetInspector>();
    auto* b=container->createCustomGUI<WidgetInspector>();
    a->setName("Inspector A");b->setName("Inspector B");
    a->setWindowId(window.getId());b->setWindowId(window.getId());
    const std::string firstPath="/First / value [data node]";
    const std::string secondPath="/Second / value [data node]";
    const auto frame=[&] {
        firstWidget->calls=secondWidget->calls=0;
        ImGui::NewFrame();
        ImGui::SetNextWindowPos(ImVec2(0,0));
        ImGui::SetNextWindowSize(io.DisplaySize);
        ImGui::Begin("Inspector test",nullptr,ImGuiWindowFlags_NoTitleBar|ImGuiWindowFlags_NoResize);
        window.draw_window();
        ImGui::End();
        ImGui::Render();
    };
    window.selectTab(a->getName());frame();frame();
    assert(firstWidget->calls==0 && secondWidget->calls==0);
    a->d_source.setValue(firstPath);frame();frame();
    assert(firstWidget->calls==1 && secondWidget->calls==0);
    assert(firstWidget->size.x>900 && firstWidget->size.y>650);
    a->d_source.setValue(secondPath);frame();frame();
    assert(firstWidget->calls==0 && secondWidget->calls==1);

    // Independent inspectors use the outer Assist layout, not nested panes.
    a->d_source.setValue(firstPath);
    b->d_source.setValue(secondPath);
    window.splitViewPane(0,true);
    window.selectViewPane(0,a->getName());
    window.selectViewPane(1,b->getName());
    frame();frame();
    assert(firstWidget->calls==1 && secondWidget->calls==1);
    assert(firstWidget->size.x>400 && firstWidget->size.x<500);
    assert(firstWidget->size.y>650 && secondWidget->size.y>650);
    a->d_source.setValue("/Missing / value [data node]");frame();
    assert(firstWidget->calls==0 && secondWidget->calls==1);
    assert(b->d_source.getValue()==secondPath);
    a->d_source.setValue("");frame();
    assert(firstWidget->calls==0 && secondWidget->calls==1);
    window.close_window();
    root->delNodeSPtr(first);root->delNodeSPtr(second);
    std::cout << "Single-widget inspector and independent Assist split views: OK\n";
}
