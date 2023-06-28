 
#pragma once

#include <memory>
#include <vector>
#include <functional>
#include <memory>
#include <list>

#include <assist/core/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/vector.h>
#include <assist/core/visual/widget/WidgetFactory.h>
#include <imfilebrowser.h>
#include <assist/core/helper/XmlLoader.h>
#include <assist/visual/MainWindow.h>
#include <assist/core/visual/custom_gui/BaseCustomGUI.h>

namespace assist::visual {

class BaseImWindow : public visual::MainWindow {
    friend class BaseCustomGUI;
public:

    BaseImWindow(const char * n);

    virtual ~BaseImWindow();

    static ImFontAtlas * getGlobalFont();

    void mouse_button_callback(int button, int action, int mods) override {
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui_ImplGlfw_MouseButtonCallback(m_window,button,action,mods);
    }

    void cursor_position_callback(double xpos, double ypos) override {
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui_ImplGlfw_CursorPosCallback(m_window,xpos,ypos);
    }

    void scroll_callback(double xoffset, double yoffset) override {
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui_ImplGlfw_ScrollCallback(m_window,xoffset,yoffset);
    }

    void cursor_enter_callback(int entered) override {
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui_ImplGlfw_CursorEnterCallback(m_window,entered);
    }



//    IMGUI_IMPL_API void     ImGui_ImplGlfw_WindowFocusCallback(GLFWwindow* window, int focused);        // Since 1.84
//    IMGUI_IMPL_API void     ImGui_ImplGlfw_MonitorCallback(GLFWmonitor* monitor, int event);

    void key_callback(int key, int scancode, int action, int mods) override {
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui_ImplGlfw_KeyCallback(m_window,key,scancode,action,mods);
    }

    void character_callback(unsigned int codepoint) override {
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui_ImplGlfw_CharCallback(m_window,codepoint);
    }

    void window_size_callback(int /*width*/, int /*height*/) override {
//        ImGui::SetCurrentContext(m_imguicontext);
//        ImGui_ImplGlfw_(m_window,codepoint);
    }

    void setName(const std::string & name) {
        visual::MainWindow::setName(name);

        for (auto it=m_gui.cbegin();it!=m_gui.cend();it++) {
            (*it)->p_window.setValue(name);
        }
    }

    const std::set<BaseCustomGUI*> & getCustomWindows() { return m_gui; }


    bool init() {
        ImGui::SetCurrentContext(m_imguicontext);

        // Setup ImGui binding
        if ( !ImGui_ImplGlfw_InitForOpenGL(m_window, true)) {
            std::cerr << "cannot ImGui_ImplGlfw_InitForOpenGL" << std::endl;
            return false;
        }

        const char* glsl_version = "#version 130";
        if (! ImGui_ImplOpenGL3_Init(glsl_version)) {
            std::cerr << "cannot ImGui_ImplOpenGL3_Init" << std::endl;
            return false;
        }

        ImGuiIO& io = ImGui::GetIO();
        io.MouseDrawCursor = false;

    //    auto * gui_ctx = core::Context::getRootContext()->internalData().get_or_create<CustomGuiContext>();
    //    gui_ctx->setWindow(this);

        return true;
    }

    virtual void draw_menu_bar() {}

    void draw() override {
        ImGui::SetCurrentContext(m_imguicontext);

        ImGui_ImplGlfw_NewFrame();
        ImGui_ImplOpenGL3_NewFrame();

        ImGui::NewFrame();

    //    ImGuiIO& io = ImGui::GetIO();
    //    io.MouseDrawCursor = false;

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(m_imguicontext->IO.DisplaySize);
        ImGui::Begin("Content", nullptr,
            ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoSavedSettings |
            ImGuiWindowFlags_NoBringToFrontOnFocus);

        testKeys();

        draw_menu_bar();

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

        draw_tabs();

    //    ImGui::End();
        ImGui::EndFrame(); // <-- Added
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    virtual void draw_tabs() {
        if (m_gui.size()>1) {
            ImGui::BeginTabBar("MainTabBar",ImGuiTabBarFlags_Reorderable);

            std::set<BaseCustomGUI*> toClose;

            for (auto it = m_gui.cbegin(); it != m_gui.cend(); ++it) {
                bool open = true;
                if (ImGui::BeginTabItem(((*it)->getName()).c_str(), &open)) {
                    (*it)->draw_from_window();
                    ImGui::EndTabItem();
                }

                if (!open)
                    toClose.insert((*it));
            }

            for (auto it=toClose.cbegin();it!=toClose.cend();it++) {
                (*it)->setWindow(NULL);
            }

            ImGui::EndTabBar();
        } else if (m_gui.size()==1) {
            (*m_gui.begin())->draw_from_window();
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

protected:
    std::set<BaseCustomGUI*> m_gui;

    inline void doOpen() {
        m_openFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
        m_openFileDialog.SetTitle("Open assist file");
        m_openFileDialog.SetTypeFilters({ ".flow" });
        if(!m_openFileDialog.IsOpened())
            m_openFileDialog.Open();
        // (optional) set browser properties

    }


    void load(const std::string & filename) {
        std::cout << "Loading file " << filename<<" ..."<<std::endl;
        if(core::helper::XmlLoader::loadXML(filename,core::Context::getRootContext()))
        {
            std::cout << " -> File : " << filename<<" loaded !"<<std::endl;
            if (std::filesystem::exists(filename + std::string(".view")))
            {
                std::cout << " -> Trying view file ...";

                if(core::helper::XmlLoader::loadView(filename + std::string(".view"),
                                                     core::Context::getRootContext()))
                {
                    std::cout << " -> View file loaded !" << std::endl;
    //                    reinitVisu();
                }
            }
        }
    }


    void doSave(std::string scene) {
        if (core::helper::XmlLoader::saveXML(scene,assist::core::Context::getRootContext())) {
            core::helper::XmlLoader::saveView(scene + std::string(".view"),assist::core::Context::getRootContext());
    //            fw->save(scene);
        }
    }

    void doSaveAs() {
        m_saveAsFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
    //		fileDialog.
        m_saveAsFileDialog.SetTitle("Save assist file");
        m_saveAsFileDialog.SetTypeFilters({ ".flow" });
        if(!m_saveAsFileDialog.IsOpened())
            m_saveAsFileDialog.Open();

        // (optional) set browser properties

    }

private:

    ImGuiContext* m_imguicontext;

    void add_custom_gui(BaseCustomGUI* g) {
        m_gui.insert(g);
    }

    virtual void remove_custom_gui(BaseCustomGUI * g) {
        m_gui.erase(g);
    }


    ImGui::FileBrowser m_openFileDialog;
    ImGui::FileBrowser m_saveAsFileDialog;
//    unsigned item_current_idx_customgui;

};

}
