#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/visual/custom_gui/CustomGUI/CustomGuiContext.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/visual/Utils.h>

namespace assist::visual {

class MenuContext: public BaseMenuBar {
public:

    virtual ~MenuContext() {}

    void draw() override {
        auto backend = core::Context::getRootContext()->internalData().get_or_create<Backend>();
        auto custom_gui = core::Context::getRootContext()->internalData().get_or_create<CustomGuiContainer>();

        auto gui_ctx = custom_gui->getContext();
        if (gui_ctx == NULL) return;

        if (gui_ctx->getWindowId()) {
            if (ImGui::MenuItem("Hide Window Editor")) {
                gui_ctx->setWindowId(0);
            }
        } else {
            if (ImGui::MenuItem("Show Window Editor")) {
                gui_ctx->setWindowId(backend->getActiveWindow()->getId());
            }
        }
    }

};

class LoadPluginMenu : public BaseMenuBar {
public:

    virtual ~LoadPluginMenu() {}

    void doLoadPlugin() {
        m_pluginFileDialog.SetPwd(assist::core::helper::PluginRepository::getPluginDirPath());

        // (optional) set browser properties
        m_pluginFileDialog.SetTitle("Open assist library");
//        m_pluginFileDialog.SetTypeFilters({ "" });
        if(!m_pluginFileDialog.IsOpened())
            m_pluginFileDialog.Open();
    }

    void update() override {
        m_pluginFileDialog.Display();
    }

    void draw() override {
        if(m_pluginFileDialog.HasSelected())
        {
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
            if (! plugins.empty()) {
                if (ImGui::BeginMenu("plugins")) {
                    for (auto it = plugins.cbegin(); it != plugins.cend(); it++)
                    {
                        ImGui::MenuItem((*it).c_str());
                    }

                    ImGui::EndMenu();
                }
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

            std::set<std::string> internal_loaded;
            core::helper::PluginRepository::getInternalLibs(internal_loaded);
            if (! internal_loaded.empty()) {
                if (ImGui::BeginMenu("internal")) {
                    for (auto it = internal_loaded.cbegin(); it != internal_loaded.cend(); it++)
                    {
                        ImGui::MenuItem((*it).c_str());
                    }

                    ImGui::EndMenu();
                }
            }

            std::set<std::string> system_loaded;
            core::helper::PluginRepository::getSystemLibs(system_loaded);
            if (! system_loaded.empty()) {
                if (ImGui::BeginMenu("system")) {
                    for (auto it = system_loaded.cbegin(); it != system_loaded.cend(); it++)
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

