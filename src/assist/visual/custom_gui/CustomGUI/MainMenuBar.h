#pragma once

#include <memory>
#include <string>
#include <assist/visual/MainWindow.h>
#include <assist/visual/ImguiWindow.h>
#include <assist/visual/custom_gui/CustomGUI/CustomGuiContext.h>
#include <assist/core/helper/PluginRepository.h>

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
                    mw->doOpen();
                }

                std::string scene = assist::core::helper::FileRepository::getScenePath();
                if (!scene.empty())
                {
                    if (ImGui::MenuItem("Save"))
                    {
                        mw->doSave(scene);
                    }
                }

                if (ImGui::MenuItem("Save as"))
                {
                    mw->doSaveAs();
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

            CustomGuiContext * gui_ctx = core::Context::getRootContext()->internalData().get_or_create<CustomGuiContext>();
            if (MainWindow::getBackend()->getWindow(gui_ctx)) {
                if (ImGui::MenuItem("Hide Window Editor")) {
                    MainWindow::getBackend()->setWindow(gui_ctx,NULL);
                }
            } else {
                if (ImGui::MenuItem("Show Window Editor")) {
                    MainWindow::getBackend()->setWindow(gui_ctx,mw);
                }
            }

            ImGui::EndMainMenuBar();
        }

        ImGui::SetCursorPosY(20);
    }


private:
    ImGui::FileBrowser m_pluginFileDialog;

};


}

