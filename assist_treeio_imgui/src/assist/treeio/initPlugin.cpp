#include <assist/treeio/TreeIOFactory.h>
#include <assist/treeio/TreeIOParser.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/treeio/binding/TreeIO_Backend.h>
#include <assist/treeio/binding/TreeIO_BaseCustomGUI.h>
#include <assist/treeio/binding/TreeIO_CustomGUI.h>
#include <assist/treeio/binding/TreeIO_WidgetInspector.h>
#include <assist/treeio/SaveStatus.h>

namespace assist::xml::imgui {



    class FileOpen : public visual::MenuBarItem {
    public:
        FileOpen()
        : visual::MenuBarItem("Open") {}

        void update() override {
            m_openFileDialog.Display();

            if (m_openFileDialog.HasSelected()) {
                std::string filename = m_openFileDialog.GetSelected().string();
                treeio::TreeIOParserRegistry::load(filename);

                m_openFileDialog.ClearSelected();
                m_openFileDialog.Close();
            }
        }

        void select() override {
            m_openFileDialog.SetPwd(m_lastFolder.empty() ? assist::core::helper::FileRepository::getScenePath() : m_lastFolder);
            m_openFileDialog.SetTitle("Open assist file");
            m_openFileDialog.SetTypeFilters({".flow"});
            if (!m_openFileDialog.IsOpened())
                m_openFileDialog.Open();
        }

    private:
        ImGui::FileBrowser m_openFileDialog;
        std::string m_lastFolder;
    };

    class FileSave : public visual::MenuBarItem {
    public:

        FileSave()
        : visual::MenuBarItem("Save") {}

        void select() override {
            std::string scene = assist::core::helper::FileRepository::getScenePath();
            treeio::TreeIOParserRegistry::save(scene);
        }
    };

    class FileSaveAs : public visual::MenuBarItem {
    public:
        FileSaveAs()
        : visual::MenuBarItem("Save As"), m_saveAsFileDialog(ImGuiFileBrowserFlags_EnterNewFilename | ImGuiFileBrowserFlags_CloseOnEsc | ImGuiFileBrowserFlags_CreateNewDir) {}

        void update() override
        {
            m_saveAsFileDialog.Display();

            if (m_saveAsFileDialog.HasSelected())
            {
                std::string scene = m_saveAsFileDialog.GetSelected().string();
                treeio::TreeIOParserRegistry::save(scene);

                m_saveAsFileDialog.ClearSelected();
                m_saveAsFileDialog.Close();
            }
        }

        void select() override
        {
            m_saveAsFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());

            m_saveAsFileDialog.SetTitle("Save assist file");
            m_saveAsFileDialog.SetTypeFilters({".flow"});
            if (!m_saveAsFileDialog.IsOpened())
                m_saveAsFileDialog.Open();
        }

    private:
        ImGui::FileBrowser m_saveAsFileDialog;
    };

    class ImguiClickParamUtilsImgui : public visual::ImguiClickParamUtils {
    public:

        ImVec4 getColor(core::BaseData * d) override {
            auto save_status = d->internalData().get<treeio::SaveStatus>();
            if (! save_status) return ImVec4(10,10,10,255);

            if (save_status->getMode() == treeio::SaveStatus::MODE_LOADED) return ImVec4(100,100,0,255);
            else if (save_status->getMode() == treeio::SaveStatus::MODE_FORCE_SAVE) return ImVec4(0,255,0,255);
            else if (save_status->getMode() == treeio::SaveStatus::MODE_FORCE_NOSAVE) return ImVec4(255,0,0,255);
            else return ImVec4(255,255,255,255);
        }

        void change_mode(core::BaseData * d) override {
            if (auto s = d->internalData().get_or_create<treeio::SaveStatus>())
                s->change_mode();
        }

    };


    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        core::Context::getRootContext()->internalData().get_or_create<visual::ImguiClickParamUtils, ImguiClickParamUtilsImgui>();

        visual::MenuBar::getMenu().childMenu("File")->addItem(visual::MenuBarItem::SPtr(new FileOpen()));
        visual::MenuBar::getMenu().childMenu("File")->addItem(visual::MenuBarItem::SPtr(new FileSave()));
        visual::MenuBar::getMenu().childMenu("File")->addItem(visual::MenuBarItem::SPtr(new FileSaveAs()));

        visual::MenuBar::getShortCut()[ImGuiKey_S] = []() {
            std::string scene = assist::core::helper::FileRepository::getScenePath();
            if (scene.empty()) return;
            treeio::TreeIOParserRegistry::save(scene);
        };

        // XmlLoader::add_loader("view",&load_view_model,&save_view_model,".flow.view",true,false);
    }

}
