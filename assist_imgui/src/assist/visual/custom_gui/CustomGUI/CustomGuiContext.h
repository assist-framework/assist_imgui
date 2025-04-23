#pragma once

#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/core/model/Base.h>
// #include <assist/core/helper/XmlLoader.h>
#include <assist/visual/window/ImguiWindow.h>
#include <assist/visual/window/MainWindow.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/visual/custom_gui/MainMenuBar.h>

namespace assist::visual {

class CustomGuiContext : public visual::BaseCustomGUI {
public:

    typedef std::shared_ptr<CustomGuiContext> SPtr;

    CustomGuiContext()
    : visual::BaseCustomGUI()
    , m_text_flow(NULL)
    , m_text_flow_view(NULL)
    , m_move_custom(NULL)
    , m_delete_custom(NULL)
    , m_custom_create_idx(0)
    {}

    void draw_custom_gui(BaseCustomGUI * custom_gui) {
        ImGui::PushID(custom_gui);
//            ImGui::SetCursorPos(ImVec2(50,y));
        ImGui::SetCursorPosX(50);
//            ImGui::Text("%s", custom_gui->getName().c_str());

        std::vector<char> buf;
        unsigned size = custom_gui->getName().size()+64;
        buf.resize(size);
        memcpy(buf.data(),custom_gui->getName().c_str(),custom_gui->getName().size());
        ImGui::PushItemWidth(400);
        if (ImGui::InputText("name", buf.data(),size,ImGuiInputTextFlags_EnterReturnsTrue)) {
            custom_gui->setName(buf.data());
        }
        ImGui::PopItemWidth();



//            ImGui::SetCursorPos(ImVec2(300,y));
//            ImGui::BeginChild("MoveMenu",ImVec2(300,0));

//        ImGui::SameLine();
//        if (ImGui::Button("Parametrize")) {
//            m_to_parametrize.insert(custom_gui);
//        }
        ImGui::SameLine();
        if (custom_gui!=this) {
            if (ImGui::Button("Delete")) {
                m_delete_custom = custom_gui;
            }
        }

        ImGui::SameLine();
//            ImGui::SetCursorPosX(ImGui::GetContentRegionAvail().x-100);
//            ImGui::SetCursorPosX(600);

        //Need to be outside of push/pop id
        std::string win("No window >");

        auto backend = core::Context::getRootContext()->internalData().get_or_create<Backend>();
        auto win_diwplay = backend->getWindow(custom_gui);
        if (win_diwplay) win = win_diwplay->getName() + " >";

        if (ImGui::Button(win.c_str())) {
            m_open_popup = true;
            m_move_custom = custom_gui;
        }
        ImGui::PopID();
    }

    void openFlow() {
        std::map<std::string,std::string> params;
        params["filename"] = core::helper::FileRepository::getScenePath();

        CustomGui::SPtr c_gui = core::Context::getRootContext()->internalData().get_or_create<CustomGui>();
        auto gui = c_gui->createCustomGUI("GuiTextEditor",params);
        if (gui) {
            m_text_flow = gui;
            auto backend = core::Context::getRootContext()->internalData().get_or_create<Backend>();
            auto curw = backend->getWindow(this);
            if (curw) backend->setWindow(gui,curw);
        }
    }

    void openView() {
        std::map<std::string,std::string> params;
        params["filename"] = core::helper::FileRepository::getParentDirectory(core::helper::FileRepository::getScenePath()) + "/." + core::helper::FileRepository::fileName(core::helper::FileRepository::getScenePath()) + ".view";

        auto c_gui = core::Context::getRootContext()->internalData().get_or_create<CustomGui>();
        auto gui = c_gui->createCustomGUI("GuiTextEditor",params);
        if (gui) {
            m_text_flow_view = gui;
            auto backend = core::Context::getRootContext()->internalData().get_or_create<Backend>();
            auto curw = backend->getWindow(this);
            if (curw) backend->setWindow(gui,curw);
        }
    }


    void draw(MainWindow *) {
        ImGui::PushID(this);
        ImGui::Text("Info:");

        ImGui::SetCursorPosX(50);
        ImGui::Text("Scene : %s",core::helper::FileRepository::getScenePath().c_str());

        auto texed = CustomGUIFactory::getFactory()->getEntries().find("GuiTextEditor");

        if (texed != CustomGUIFactory::getFactory()->getEntries().cend()) {
            if (m_text_flow == NULL) {
                ImGui::SameLine();
                if (ImGui::Button("Open.flow")) {
                    openFlow();
                }
            }

            if (m_text_flow_view == NULL) {
                ImGui::SameLine();
                if (ImGui::Button("Open.vew")) {
                    openView();
                }
            }
        }

        ImGui::SetCursorPosX(50);
        ImGui::Text("Scheduler FPS = %d",core::helper::Scheduler::getFPS());


        ImGui::Separator();

//        ImGui::SetCursorPosX(p[0]);
        ImGui::Text("Custom Gui:");

        ImGui::SameLine();

        std::vector<std::string> custom_gui;
        for( auto & el : CustomGUIFactory::getEntries() ) {
            custom_gui.push_back(el.first);
        }

        ImGui::PushItemWidth(200);
        visual::comboSelection(custom_gui,m_custom_create_idx,"");
        ImGui::PopItemWidth();
        ImGui::SameLine();

        if (ImGui::Button("Create")) {
            if (m_custom_create_idx<custom_gui.size()) {
                auto c_gui = core::Context::getRootContext()->internalData().get_or_create<CustomGui>();
                auto gui = c_gui->createCustomGUI(custom_gui[m_custom_create_idx]);
                if (gui) {
                    auto backend = core::Context::getRootContext()->internalData().get_or_create<Backend>();
                    auto curw = backend->getWindow(this);
                    if (curw) backend->setWindow(gui,curw);
                }
            }
        }

//        double y = ImGui::GetCursorPosY();
//        unsigned w = 0;

        m_open_popup = false;
        draw_custom_gui(this);
        auto c_gui = core::Context::getRootContext()->internalData().get_or_create<CustomGui>();
        for (auto it=c_gui->getCustomGui().cbegin();it!=c_gui->getCustomGui().cend();it++) {
            draw_custom_gui((*it).get());
        }

        //the destructor will notify -> the customgui and the delete function -> notify backend to remove from windows
        if (m_delete_custom) c_gui->del_custom_gui(m_delete_custom);
        m_delete_custom = NULL;

        auto backend = core::Context::getRootContext()->internalData().get_or_create<Backend>();

        std::vector<MainWindow*> windows;
        backend->getMainWindows(windows);

        if (m_open_popup)
            ImGui::OpenPopup("MoveToWindow");

        if (m_move_custom && ImGui::BeginPopup("MoveToWindow")) {
            auto displayw = backend->getWindow(m_move_custom);

            for (unsigned i=0;i<windows.size();i++) {
                if (displayw == windows[i]) continue;

                if (ImGui::MenuItem(windows[i]->getName().c_str())) {
                    backend->setWindow(m_move_custom,windows[i]);
                }
            }
            if (ImGui::MenuItem("New window")) {
                assist::core::helper::Scheduler::executeLater([this,custom_gui] {
                    ImguiWindow * window;
                    std::string name = std::string("external_window_") + std::to_string((long) &window);
                    window = assist::visual::MainWindow::create<assist::visual::ImguiWindow>(name.c_str(), 25);
                    if (window==NULL) {
                        std::cerr << "Cannot create external glfw window" << std::endl;
                        return;
                    }
                    auto backend = core::Context::getRootContext()->internalData().get_or_create<Backend>();
                    backend->setWindow(m_move_custom,window);
                });
            }
            ImGui::EndPopup();
        } else m_move_custom = NULL;

        ImGui::Separator();
        ImGui::Separator();

//        ImVec2 p = ImGui::GetCursorScreenPos();
        ImGui::Text("Windows:");
        for (unsigned i=0;i<windows.size();i++) {
            ImGui::SetCursorPosX(50);

            MainWindow * main_w = windows[i];
            ImGui::PushID(main_w);

            std::vector<char> buf;
            unsigned size = main_w->getName().size()+64;
            buf.resize(size);
            memcpy(buf.data(),main_w->getName().c_str(),main_w->getName().size());
            ImGui::PushItemWidth(400);
            if (ImGui::InputText("name", buf.data(),size,ImGuiInputTextFlags_EnterReturnsTrue)) {
                main_w->setName(buf.data());
            }
            ImGui::PopItemWidth();

            ImGui::SameLine();
            double f = main_w->getFrequency();
            ImGui::PushItemWidth(100);
            if (ImGui::InputDouble("Frequency", &f,ImGuiInputTextFlags_EnterReturnsTrue)) {
                main_w->setFrequency(f);
            }
            ImGui::PopItemWidth();

            auto pos = main_w->getPos();

            ImGui::SameLine();
            ImGui::PushItemWidth(100);
            if (ImGui::InputInt("x", &pos.first,ImGuiInputTextFlags_EnterReturnsTrue)) {
                main_w->setPos(pos);
            }
            ImGui::PopItemWidth();

            ImGui::SameLine();
            ImGui::PushItemWidth(100);
            if (ImGui::InputInt("y", &pos.second,ImGuiInputTextFlags_EnterReturnsTrue)) {
                main_w->setPos(pos);
            }
            ImGui::PopItemWidth();



            auto wsize = main_w->getSize();
            ImGui::SameLine();
            ImGui::PushItemWidth(100);
            if (ImGui::InputInt("w", &wsize.first,ImGuiInputTextFlags_EnterReturnsTrue)) {
                main_w->setSize(wsize);
            }
            ImGui::PopItemWidth();

            ImGui::SameLine();
            ImGui::PushItemWidth(100);
            if (ImGui::InputInt("h", &wsize.second,ImGuiInputTextFlags_EnterReturnsTrue)) {
                main_w->setSize(wsize);
            }
            ImGui::PopItemWidth();


            ImGui::PopID();
        }

//        std::set<BaseCustomGUI*> draw_p = m_to_parametrize;
//        for (auto it=draw_p.begin();it!=draw_p.end();it++) {
//            draw_parametrize(*it);
//        }

        ImGui::PopID();
    }

    const std::type_info& getTypeInfo() const {
        return typeid(*this);
    }

private:
    BaseCustomGUI* m_text_flow;
    BaseCustomGUI* m_text_flow_view;
    BaseCustomGUI* m_move_custom; // custom_gui_to_move from menu
    BaseCustomGUI* m_delete_custom; // custom_gui_to_delete from menu
    unsigned m_custom_create_idx;
    bool m_open_popup;
};

}
