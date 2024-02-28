#pragma once

#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/core/model/Base.h>
#include <assist/core/helper/XmlLoader.h>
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

//    const std::string & getName() const { return "CustomGuiContext"; }

//    virtual ~CustomGuiContext() {

//    }


    void notifySetWindow(MainWindow* mw) override {
        if (mw) {
            p_window.setValue(mw->getName());
            MainMenuBar::getMenuBar()->setMainWindow(mw);
        }
    }


//    void draw_parametrize(BaseCustomGUI* gui) {
//        bool continue_parametrize = true;
//        if (ImGui::Begin(gui->getName().c_str(),&continue_parametrize)) {
//            for (auto it = gui->getParams().cbegin(); it != gui->getParams().cend(); it++)
//            {
//                auto params = *it;

//                if (ImGui::TreeNode(params->getName().c_str()))
//                {
//                    auto data = params->internalData().get<visual::WidgetData>();

//                    if (data == NULL)
//                    {
//                        auto new_data = WidgetFactory::getFactory()->create(params);
//                        params->internalData().set<WidgetData>(new_data);
//                        data = new_data;
//                    }

//                    data->draw(ImGui::GetContentRegionAvail().x, -1);

//                    ImGui::TreePop();
//                }
//            }

//            if(gui->getParams().empty())
//                ImGui::TextWrapped("No parameter available");

//            ImGui::End();
//        }

//        if (!continue_parametrize)
//            m_to_parametrize.erase(gui);
//    }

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
        auto win_diwplay = MainWindow::getBackend()->getWindow(custom_gui);
        if (win_diwplay) win = win_diwplay->getName() + " >";

        if (ImGui::Button(win.c_str())) {
            m_open_popup = true;
            m_move_custom = custom_gui;
        }
        ImGui::PopID();
    }


//    CustomGuiContext::SPtr gui_ctx = core::Context::getRootContext()->internalData().get<CustomGuiContext>().lock();
//    if (gui_ctx == NULL) return;

//    for (auto it=gui_ctx->getCustomGui().cbegin();it!=gui_ctx->getCustomGui().cend();it++) {
//        if ((*it)->p_window.getValue() == name) {
//            MainWindow::getBackend()->setWindow(*it,window);
//        }
//    }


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
                    std::map<std::string,std::string> params;
                    params["filename"] = core::helper::FileRepository::getScenePath();

                    auto gui = CustomGUIFactory::createCustomGUI("GuiTextEditor",params);
                    if (gui) {
                        m_text_flow = gui;
                        auto curw = MainWindow::getBackend()->getWindow(this);
                        if (curw) MainWindow::getBackend()->setWindow(gui,curw);
                    }
                }
            }

            if (m_text_flow_view == NULL) {
                ImGui::SameLine();
                if (ImGui::Button("Open.vew")) {
                    ImGui::SameLine();
                    std::map<std::string,std::string> params;
                    params["filename"] = core::helper::FileRepository::getScenePath() + ".view";

                    auto gui = CustomGUIFactory::createCustomGUI("GuiTextEditor",params);
                    if (gui) {
                        m_text_flow_view = gui;
                        auto curw = MainWindow::getBackend()->getWindow(this);
                        if (curw) MainWindow::getBackend()->setWindow(gui,curw);
                    }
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
                auto gui = CustomGUIFactory::createCustomGUI(custom_gui[m_custom_create_idx]);
                if (gui) {
                    MainWindow::getBackend()->add_custom_gui(gui);
                    auto curw = MainWindow::getBackend()->getWindow(this);
                    if (curw) MainWindow::getBackend()->setWindow(gui,curw);
                }
            }
        }

//        double y = ImGui::GetCursorPosY();
//        unsigned w = 0;

        m_open_popup = false;
        draw_custom_gui(this);
        for (auto it=MainWindow::getBackend()->getCustomGui().begin();it!=MainWindow::getBackend()->getCustomGui().cend();it++) {
            auto * custom_gui = (*it);
            draw_custom_gui(custom_gui);
        }

        //the destructor will notify -> the customgui and the delete function -> notify backend to remove from windows
        if (m_delete_custom) delete m_delete_custom;
        m_delete_custom = NULL;

        std::vector<MainWindow*> windows;
        MainWindow::getBackend()->getMainWindows(windows);

        if (m_open_popup)
            ImGui::OpenPopup("MoveToWindow");

        if (m_move_custom && ImGui::BeginPopup("MoveToWindow")) {
            auto displayw = MainWindow::getBackend()->getWindow(m_move_custom);

            for (unsigned i=0;i<windows.size();i++) {
                if (displayw == windows[i]) continue;

                if (ImGui::MenuItem(windows[i]->getName().c_str())) {
                    MainWindow::getBackend()->setWindow(m_move_custom,windows[i]);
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
                    MainWindow::getBackend()->setWindow(m_move_custom,window);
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

    virtual void setWindow(MainWindow* mw) {
        p_window.setValue(mw->getName());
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
