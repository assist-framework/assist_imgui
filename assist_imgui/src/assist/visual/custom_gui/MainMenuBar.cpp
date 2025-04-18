#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/visual/custom_gui/CustomGUI/CustomGuiContext.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/visual/Utils.h>

namespace assist::visual {

// class MenuFile : public MenuBarItem {
// public:

//     MenuFile()
//     : m_saveAsFileDialog(ImGuiFileBrowserFlags_EnterNewFilename|ImGuiFileBrowserFlags_CloseOnEsc|ImGuiFileBrowserFlags_CreateNewDir){}

//     void draw_menu(MainWindow * /*mw*/) override {
//         doLoadSave();

//         if (ImGui::BeginMenu("File")) {
//             if (ImGui::MenuItem("Open"))
//             {
//                 doOpen();
//             }

//             std::string scene = assist::core::helper::FileRepository::getScenePath();
//             if (!scene.empty())
//             {
//                 if (ImGui::MenuItem("Save"))
//                 {
//                     doSave(scene);
//                 }
//             }

//             if (ImGui::MenuItem("Save as"))
//             {
//                 doSaveAs();
//             }


//             if (ImGui::MenuItem("Reload"))
//             {
//                 core::Context::getRootContext()->clear();
//                 core::Context::getRootContext()->loadXML(scene);
//             }

//             ImGui::EndMenu();
//         }
//     }



//     inline void doLoadSave() {
//         m_openFileDialog.Display();
//         m_saveAsFileDialog.Display();

//         if(m_openFileDialog.HasSelected())
//         {
//             core::Context::getRootContext()->loadXML(m_openFileDialog.GetSelected().string());
//             m_openFileDialog.ClearSelected();
//             m_openFileDialog.Close();

//         }

//         if(m_saveAsFileDialog.HasSelected())
//         {
//             doSave(m_saveAsFileDialog.GetSelected().string());
//             m_saveAsFileDialog.ClearSelected();
//             m_saveAsFileDialog.Close();
//         }
//     }

//     inline void doOpen() {
//         m_openFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
//         m_openFileDialog.SetTitle("Open assist file");
//         m_openFileDialog.SetTypeFilters({ ".flow" });
//         if(!m_openFileDialog.IsOpened())
//             m_openFileDialog.Open();
//         // (optional) set browser properties

//     }

//     inline void doSave(const std::string & scene) {
//         assist::core::Context::getRootContext()->saveXML(scene);
//     }

//     inline void doSaveAs() {
//         m_saveAsFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
//     //		fileDialog.
//         m_saveAsFileDialog.SetTitle("Save assist file");
//         m_saveAsFileDialog.SetTypeFilters({ ".flow" });
//         if(!m_saveAsFileDialog.IsOpened())
//             m_saveAsFileDialog.Open();

//         // (optional) set browser properties
//     }

// private:

//     ImGui::FileBrowser m_openFileDialog;
//     ImGui::FileBrowser m_saveAsFileDialog;
// };

class MenuContext: public BaseMenuBar {
public:

    void draw() override {
        auto backend = core::Context::getRootContext()->internalData().get_or_create<Backend>();

        if (backend->getWindow(&gui_ctx)) {
            if (ImGui::MenuItem("Hide Window Editor")) {
                backend->setWindow(&gui_ctx,NULL);
            }
        } else {
            if (ImGui::MenuItem("Show Window Editor")) {
                backend->setWindow(&gui_ctx,backend->getActiveWindow());
            }
        }
    }

private:
    CustomGuiContext gui_ctx;
};

class LoadPluginMenu : public BaseMenuBar {
public:

    void doLoadPlugin() {
        m_pluginFileDialog.SetPwd(assist::core::helper::PluginRepository::getPluginDirPath());

        // (optional) set browser properties
        m_pluginFileDialog.SetTitle("Open assist library");
        m_pluginFileDialog.SetTypeFilters({ ".so" });
        if(!m_pluginFileDialog.IsOpened())
            m_pluginFileDialog.Open();
    }

    void update() {
        m_pluginFileDialog.Display();
    }

    void draw() override {
        if(m_pluginFileDialog.HasSelected())
        {
            std::cout << "Loading lib : " << m_pluginFileDialog.GetSelected().string() << " ..."<< std::endl;
            core::helper::PluginRepository::load_plugin(m_pluginFileDialog.GetSelected().string());
            m_pluginFileDialog.ClearSelected();
            m_pluginFileDialog.Close();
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

            std::set<std::string> other_loaded;
            core::helper::PluginRepository::getAllOtherPlugins(other_loaded);
            if (! other_loaded.empty()) {
                if (ImGui::BeginMenu("other")) {
                    for (auto it = other_loaded.cbegin(); it != other_loaded.cend(); it++)
                    {
                        ImGui::MenuItem((*it).c_str());
                    }

                    ImGui::EndMenu();
                }
            }

            ImGui::EndMenu();
        }
    }

private:
    ImGui::FileBrowser m_pluginFileDialog;
};

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {

    auto & main_menu = MenuBar::getMenu();

    main_menu.childMenu("File");

    main_menu.addItem(BaseMenuBar::SPtr(new LoadPluginMenu()));
    main_menu.addItem(BaseMenuBar::SPtr(new MenuContext()));

}

}

