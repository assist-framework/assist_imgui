
#pragma once

#include <memory>
#include <vector>
#include <functional>
#include <memory>
#include <list>

#include <assist/core/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/vector.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <imfilebrowser.h>
#include <assist/core/helper/XmlLoader.h>
#include <assist/visual/MainWindow.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>

namespace assist::visual {

class ImguiWindow : public visual::MainWindow {
    friend class BaseCustomGUI;
public:

    ImguiWindow(const char * n)
    : MainWindow(n) {
        m_imguicontext = ImGui::CreateContext(getGlobalFont());
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui::GetIO().IniFilename = NULL;
    }

    virtual ~ImguiWindow() {
        ImGui::DestroyContext(m_imguicontext);
    }

    static ImFontAtlas * getGlobalFont();

    void setContext() override {
        ImGui::SetCurrentContext(m_imguicontext);
    }

//    void setName(const std::string & name) {
//        visual::MainWindow::setName(name);

//        for (auto it=m_gui.cbegin();it!=m_gui.cend();it++) {
//            (*it)->p_window.setValue(name);
//        }
//    }

//    const std::set<BaseCustomGUI*> & getCustomWindows() { return m_gui; }

    bool init() override {
        const char* glsl_version = "#version 130";
        if (! ImGui_ImplOpenGL3_Init(glsl_version)) {
            std::cerr << "cannot ImGui_ImplOpenGL3_Init" << std::endl;
            return false;
        }

        ImGuiIO& io = ImGui::GetIO();
        io.MouseDrawCursor = false;

        return true;
    }

    void draw(MenuBar * menu) override {
        ImGui_ImplOpenGL3_NewFrame();

        ImGui::NewFrame();

//        ImGuiIO& io = ImGui::GetIO();
    //    io.MouseDrawCursor = false;
//        std::cout << "MY MOUSE =" << io.MousePos.x << std::endl;

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(m_imguicontext->IO.DisplaySize);
        ImGui::Begin("Content", nullptr,
            ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoSavedSettings |
            ImGuiWindowFlags_NoBringToFrontOnFocus);

        testKeys();

        if (menu)
            menu->draw_menu(this);

        draw_tabs();

        m_openFileDialog.Display();
        m_saveAsFileDialog.Display();

        if(m_openFileDialog.HasSelected())
        {
            load(m_openFileDialog.GetSelected().string());
            m_openFileDialog.ClearSelected();
            m_openFileDialog.Close();

        }

        if(m_saveAsFileDialog.HasSelected())
        {
            doSave(m_saveAsFileDialog.GetSelected().string());
            m_saveAsFileDialog.ClearSelected();
            m_saveAsFileDialog.Close();
        }

        ImGui::End();
        ImGui::EndFrame(); // <-- Added
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    void draw_tabs() {
        auto & gui = MainWindow::getBackend()->getCustomGui(this);

        if (gui.size()>1) {
            ImGui::BeginTabBar("MainTabBar",ImGuiTabBarFlags_Reorderable);

            std::set<BaseCustomGUI*> toClose;

            for (auto it = gui.cbegin(); it != gui.cend(); ++it) {
                bool open = true;
                if (ImGui::BeginTabItem(((*it)->getName()).c_str(), &open)) {
                    (*it)->draw_from_window();
                    ImGui::EndTabItem();
                }

                if (!open)
                    toClose.insert((*it));
            }

            for (auto it=toClose.cbegin();it!=toClose.cend();it++) {
                MainWindow::getBackend()->setWindow(*it,NULL);
            }

            ImGui::EndTabBar();
        } else if (gui.size()==1) {
            (*gui.begin())->draw_from_window();
        }
    }

    void testKeys() {
        //Save
        if(testCtrl_plus_Key(ImGuiKey_S))
        {
            if (assist::core::helper::FileRepository::getScenePath().empty())
                doSaveAs();
            else
                doSave(assist::core::helper::FileRepository::getScenePath());
        }
    }

    static inline bool testCtrl_plus_Key(ImGuiKey imKey)
    {
        static int s_state = 0;
        if( s_state == 0 )
        {
            if( ImGui::GetKeyPressedAmount(ImGuiKey_LeftCtrl,1000,1) || ImGui::IsKeyDown(ImGuiKey_LeftCtrl)
                || ImGui::GetKeyPressedAmount(ImGuiKey_RightCtrl,1000,1) || ImGui::IsKeyDown(ImGuiKey_RightCtrl))
                s_state = 1;
        }
        if( s_state == 1 )
        {
            if(ImGui::GetKeyPressedAmount(imKey,1000,1))
                s_state = 2;
            else if(!ImGui::IsKeyDown(ImGuiKey_LeftCtrl) && !ImGui::IsKeyDown(ImGuiKey_RightCtrl))
                s_state = 0;
        }
        if( s_state == 2 )
        {
            s_state = 0;
            return true;
        }
        return false;
    }

    void doOpen() override {
        m_openFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
        m_openFileDialog.SetTitle("Open assist file");
        m_openFileDialog.SetTypeFilters({ ".flow" });
        if(!m_openFileDialog.IsOpened())
            m_openFileDialog.Open();
        // (optional) set browser properties

    }

    void doSave(const std::string & scene) override {
        if (assist::core::Context::getRootContext()->saveXML(scene)) {
            assist::core::Context::getRootContext()->saveView(scene + std::string(".view"));
    //            fw->save(scene);
        }
    }

    void doSaveAs() override {
        m_saveAsFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
    //		fileDialog.
        m_saveAsFileDialog.SetTitle("Save assist file");
        m_saveAsFileDialog.SetTypeFilters({ ".flow" });
        if(!m_saveAsFileDialog.IsOpened())
            m_saveAsFileDialog.Open();

        // (optional) set browser properties

    }

protected:

    void load(const std::string & filename) {
        std::cout << "Loading file " << filename<<" ..."<<std::endl;
        if(core::Context::getRootContext()->loadXML(filename))
        {
            std::cout << " -> File : " << filename<<" loaded !"<<std::endl;
            if (std::filesystem::exists(filename + std::string(".view")))
            {
                std::cout << " -> Trying view file ...";

                if(core::Context::getRootContext()->loadView(filename + std::string(".view")))
                {
                    std::cout << " -> View file loaded !" << std::endl;
    //                    reinitVisu();
                }
            }
        }
    }

private:
    ImGuiContext* m_imguicontext;

    ImGui::FileBrowser m_openFileDialog;
    ImGui::FileBrowser m_saveAsFileDialog;
//    unsigned item_current_idx_customgui;



};

}
