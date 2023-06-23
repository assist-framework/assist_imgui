#include <GL/glew.h>

#include <assist/core/visual/ImGuiWindow.h>
#include <assist/core/visual/imgui.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/core/visual/custom_gui/CustomGuiContext.h>

namespace assist::visual {

static ImFontAtlas s_shared_font_atlas;

ImFontAtlas * ImGuiMainWindow::getGlobalFont() {
    return &s_shared_font_atlas;
}

ImGuiMainWindow::ImGuiMainWindow()
: visual::MainWindow("Assist Main window") {
    m_imguicontext = ImGui::CreateContext(getGlobalFont());
    ImGui::SetCurrentContext(m_imguicontext);

    ImGui::GetIO().IniFilename = NULL;

    m_openFileDialog = ImGui::FileBrowser(ImGuiFileBrowserFlags_EnterNewFilename);
    m_pluginFileDialog = ImGui::FileBrowser(ImGuiFileBrowserFlags_EnterNewFilename);
    m_saveAsFileDialog = ImGui::FileBrowser(ImGuiFileBrowserFlags_EnterNewFilename);
}

ImGuiMainWindow::~ImGuiMainWindow() {
    ImGui::DestroyContext(m_imguicontext);
}

void ImGuiMainWindow::draw() {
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

    if (m_gui.size() == 1) {
        (*m_gui.begin())->draw_from_window();
    } else if (m_gui.size() > 1) {
        ImGui::BeginTabBar("MainTabBar",ImGuiTabBarFlags_Reorderable);

        for (auto it = m_gui.begin(); it != m_gui.end(); ++it) {
            bool open = true;
            if (ImGui::BeginTabItem(((*it)->getName()).c_str(), &open)) {
                (*it)->draw_from_window();
                ImGui::EndTabItem();
            }

            if (!open) {
                (*it)->setWindow(NULL);
            }
        }

        ImGui::EndTabBar();
    }

//    ImGui::End();
    ImGui::EndFrame(); // <-- Added
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

}

bool ImGuiMainWindow::init() {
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

void ImGuiMainWindow::testKeys()
{
    //Save
    if(testCtrl_plus_Key(ImGuiKey_S))
    {
        doSave(assist::core::helper::FileRepository::getScenePath());
    }
}


inline void ImGuiMainWindow::doOpen() {
    m_openFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
    m_openFileDialog.SetTitle("Open assist file");
    m_openFileDialog.SetTypeFilters({ ".flow" });
    if(!m_openFileDialog.IsOpened())
        m_openFileDialog.Open();
    // (optional) set browser properties

}

void ImGuiMainWindow::doLoadPlugin() {
    m_pluginFileDialog.SetPwd(assist::core::helper::PluginRepository::getPluginDirPath());

    // (optional) set browser properties
    m_pluginFileDialog.SetTitle("Open assist library");
    m_pluginFileDialog.SetTypeFilters({ ".so" });
    if(!m_pluginFileDialog.IsOpened())
        m_pluginFileDialog.Open();
}

void ImGuiMainWindow::doSave(std::string scene) {
    if (core::helper::XmlLoader::saveXML(scene,assist::core::Context::getRootContext())) {
        core::helper::XmlLoader::saveView(scene + std::string(".view"),assist::core::Context::getRootContext());
//            fw->save(scene);
    }
}

void ImGuiMainWindow::doSaveAs() {
    m_saveAsFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
//		fileDialog.
    m_saveAsFileDialog.SetTitle("Save assist file");
    m_saveAsFileDialog.SetTypeFilters({ ".flow" });
    if(!m_saveAsFileDialog.IsOpened())
        m_saveAsFileDialog.Open();

    // (optional) set browser properties

}

void ImGuiMainWindow::load(const std::string & filename) {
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

void ImGuiMainWindow::draw_menu_bar() {
//        ImGuiIO& io = ImGui::GetIO();

    m_openFileDialog.Display();
    m_pluginFileDialog.Display();
    m_saveAsFileDialog.Display();

    if(m_openFileDialog.HasSelected())
    {
        load(m_openFileDialog.GetSelected().string());
        m_openFileDialog.ClearSelected();
        m_openFileDialog.Close();

    }
    if(m_pluginFileDialog.HasSelected())
    {
        std::cout << "Loading lib : " << m_pluginFileDialog.GetSelected().string() << " ..."<< std::endl;
        core::helper::PluginRepository::load_plugin(m_pluginFileDialog.GetSelected().string());
        m_pluginFileDialog.ClearSelected();
        m_pluginFileDialog.Close();
    }
    if(m_saveAsFileDialog.HasSelected())
    {
        doSave(m_saveAsFileDialog.GetSelected().string());
        m_saveAsFileDialog.ClearSelected();
        m_saveAsFileDialog.Close();
    }

    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("File"))
        {
            if (ImGui::MenuItem("Open"))
            {
                doOpen();
            }

            std::string scene = assist::core::helper::FileRepository::getScenePath();
            if (!scene.empty())
            {
                if (ImGui::MenuItem("Save"))
                {
                    doSave(scene);
                }
            }

            if (ImGui::MenuItem("Save as"))
            {
                doSaveAs();
            }

            ImGui::EndMenu();
        }


        if (ImGui::BeginMenu("Plugins"))
        {
            if (ImGui::MenuItem("load..."))
            {
                doLoadPlugin();
            }

            std::set<std::string> plugins;
            core::helper::PluginRepository::getLoadedPlugins(plugins);
            for (auto it = plugins.cbegin(); it != plugins.cend(); it++)
            {
                ImGui::MenuItem((*it).c_str());
            }

            std::set<std::string> auto_loaded;
            core::helper::PluginRepository::getAutoLoadedPlugins(auto_loaded);
            if (! auto_loaded.empty()) {
                if (ImGui::BeginMenu("autoload")) {
                    for (auto it = auto_loaded.cbegin(); it != auto_loaded.cend(); it++)
                    {
                        ImGui::MenuItem((*it).c_str());
                    }

                    ImGui::EndMenu();
                }
            }

            ImGui::EndMenu();
        }


//        if (ImGui::BeginMenu("Create Gui")) {
//            for( auto el : CustomGUIFactory::getEntries() ) {
//                if (ImGui::MenuItem(el.first.c_str())) {
//                    auto gui = CustomGUIFactory::createCustomGUI(el.first);
//                    if (gui) {
//                        auto * gui_ctx = core::Context::getRootContext()->internalData().get_or_create<CustomGuiContext>();
//                        gui_ctx->add_custom_gui(gui);
//                    }
//                }
//            }
//            ImGui::EndMenu();
//        }

        auto * gui_ctx = core::Context::getRootContext()->internalData().get_or_create<CustomGuiContext>();
        if (gui_ctx->getWindow()) {
            if (ImGui::MenuItem("Hide Window Editor")) {
                gui_ctx->setWindow(NULL);
            }
        } else {
            if (ImGui::MenuItem("Show Window Editor")) {
                gui_ctx->setWindow(this);
            }
        }

        ImGui::EndMainMenuBar();
    }

    ImGui::SetCursorPosY(20);
}

}
