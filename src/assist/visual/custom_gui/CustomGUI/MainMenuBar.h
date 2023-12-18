#pragma once

#include <memory>
#include <string>
#include <assist/visual/MainWindow.h>
#include <assist/visual/ImguiWindow.h>
#include <assist/visual/custom_gui/CustomGUI/CustomGuiContext.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/visual/custom_gui/CustomGUI/Utils.h>

namespace assist::visual {

class MainMenuBar : public MenuBar {
public:

    void doLoadPlugin() {
        m_pluginFileDialog.SetPwd(assist::core::helper::PluginRepository::getPluginDirPath());

        // (optional) set browser properties
        m_pluginFileDialog.SetTitle("Open assist library");
        m_pluginFileDialog.SetTypeFilters({ ".so" });
        if(!m_pluginFileDialog.IsOpened())
            m_pluginFileDialog.Open();
    }


    void draw_menu(MainWindow * mw) override {
        testKeys();

        doLoadSave();

        m_pluginFileDialog.Display();

        if(m_pluginFileDialog.HasSelected())
        {
            std::cout << "Loading lib : " << m_pluginFileDialog.GetSelected().string() << " ..."<< std::endl;
            core::helper::PluginRepository::load_plugin(m_pluginFileDialog.GetSelected().string());
            m_pluginFileDialog.ClearSelected();
            m_pluginFileDialog.Close();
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

            CustomGuiContext::SPtr gui_ctx = core::Context::getRootContext()->internalData().get<CustomGuiContext>().lock();
            if (gui_ctx) {
                if (MainWindow::getBackend()->getWindow(gui_ctx.get())) {
                    if (ImGui::MenuItem("Hide Window Editor")) {
                        MainWindow::getBackend()->setWindow(gui_ctx.get(),NULL);
                    }
                } else {
                    if (ImGui::MenuItem("Show Window Editor")) {
                        MainWindow::getBackend()->setWindow(gui_ctx.get(),mw);
                    }
                }
            }

            ImGui::EndMainMenuBar();
        }

        ImGui::SetCursorPosY(20);
    }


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

    inline void doLoadSave() {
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
    }

    inline void doOpen() {
        m_openFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
        m_openFileDialog.SetTitle("Open assist file");
        m_openFileDialog.SetTypeFilters({ ".flow" });
        if(!m_openFileDialog.IsOpened())
            m_openFileDialog.Open();
        // (optional) set browser properties

    }

    inline void doSave(const std::string & scene) {
        if (assist::core::Context::getRootContext()->saveXML(scene)) {
            assist::core::Context::getRootContext()->saveView(scene + std::string(".view"));
    //            fw->save(scene);
        }
    }

    inline void doSaveAs() {
        m_saveAsFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
    //		fileDialog.
        m_saveAsFileDialog.SetTitle("Save assist file");
        m_saveAsFileDialog.SetTypeFilters({ ".flow" });
        if(!m_saveAsFileDialog.IsOpened())
            m_saveAsFileDialog.Open();

        // (optional) set browser properties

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

private:
    ImGui::FileBrowser m_pluginFileDialog;
    ImGui::FileBrowser m_openFileDialog;
    ImGui::FileBrowser m_saveAsFileDialog;
};


}

