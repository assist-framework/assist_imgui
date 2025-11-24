#include <assist/xml/XMLFactory.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/visual/custom_gui/MainMenuBar.h>
#include <fstream>
#include <assist/xml/imgui/Backend.h>
#include <assist/xml/imgui/BaseCustomGUI.h>
#include <assist/xml/imgui/CustomGUI.h>
#include <assist/xml/imgui/WidgetInspector.h>
#include <assist/xml/SaveStatus.h>

namespace assist::xml::imgui
{



    class FileOpenXML : public visual::MenuBarItem
    {
    public:
        FileOpenXML()
            : visual::MenuBarItem("Open Xml"), m_rememberPath(true)
        {
            loadLastFolder();
        }

        void update() override
        {
            m_openFileDialog.Display();



            if (m_openFileDialog.HasSelected())
            {

                std::string selectedFile = m_openFileDialog.GetSelected().string();
                RootTreeElement::SPtr loaded = assist::xml::XmlLoader::load_document(selectedFile);
                if (!loaded)
                {
                    std::cerr << "Cannot read flow file: " << selectedFile << std::endl;
                    return;
                }

                bool success = assist::xml::XMLFactory::load(assist::core::Context::getRootContext(), loaded.get());

                if (success)
                {
                    assist::core::helper::FileRepository::setScenePath(selectedFile);
                    if (m_rememberPath)
                    {
                        saveLastFolder(m_openFileDialog.GetPwd());
                    }
                }

                m_openFileDialog.ClearSelected();
                m_openFileDialog.Close();
            }
        }

        void select() override
        {
            m_openFileDialog.SetPwd(m_lastFolder.empty() ? assist::core::helper::FileRepository::getScenePath() : m_lastFolder);
            m_openFileDialog.SetTitle("Open assist file");
            m_openFileDialog.SetTypeFilters({".flow"});
            if (!m_openFileDialog.IsOpened())
                m_openFileDialog.Open();
        }

    private:
        ImGui::FileBrowser m_openFileDialog;
        std::string m_lastFolder;
        bool m_rememberPath;

        void loadLastFolder()
        {
            std::ifstream file("last_folder.txt");
            if (file.is_open())
            {
                std::getline(file, m_lastFolder);
                file.close();
            }
        }

        void saveLastFolder(const std::string &folder)
        {
            std::ofstream file("last_folder.txt");
            if (file.is_open())
            {
                file << folder;
                file.close();
            }
        }
    };

    class FileSaveXML : public visual::MenuBarItem
    {
    public:
        FileSaveXML()
            : visual::MenuBarItem("Save Xml") {}

        void select() override
        {
            std::string scene = assist::core::helper::FileRepository::getScenePath();
            if (!scene.empty()) {
                if (save_context_model(scene))
                    save_context_view();
            }
        }
    };

    class FileSaveAsXML : public visual::MenuBarItem
    {
    public:
        FileSaveAsXML()
            : visual::MenuBarItem("Save As Xml"), m_saveAsFileDialog(ImGuiFileBrowserFlags_EnterNewFilename | ImGuiFileBrowserFlags_CloseOnEsc | ImGuiFileBrowserFlags_CreateNewDir) {}

        void update() override
        {
            m_saveAsFileDialog.Display();

            if (m_saveAsFileDialog.HasSelected())
            {
                std::string scene = m_saveAsFileDialog.GetSelected().string();
                if (!scene.empty())
                {
                    if (save_context_model(scene)) {
                        save_context_view();

                    }
                }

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





    class ImguiClickParamUtilsXML : public visual::ImguiClickParamUtils {
    public:

        ImVec4 getColor(core::BaseData * d) override {
            auto save_status = d->internalData().get<SaveStatus>();
            if (! save_status) return ImVec4(255,255,255,255);

            if (save_status->getMode() == SaveStatus::MODE_SAVE_LOADED) return ImVec4(255,255,0,255);
            else if (save_status->getMode() == SaveStatus::MODE_FORCE_SAVE) return ImVec4(0,255,0,255);
            else if (save_status->getMode() == SaveStatus::MODE_FORCE_NOSAVE) return ImVec4(255,0,0,255);
            else return ImVec4(255,255,255,255);
        }

        void change_mode(core::BaseData * d) override {
            auto save_status = d->internalData().get_or_create<SaveStatus>();

            if (save_status->getMode() == SaveStatus::MODE_NORMAL) save_status->setMode(SaveStatus::MODE_FORCE_SAVE);
            else if (save_status->getMode() == SaveStatus::MODE_FORCE_SAVE) save_status->setMode(SaveStatus::MODE_FORCE_NOSAVE);
            else if (save_status->getMode() == SaveStatus::MODE_FORCE_NOSAVE) save_status->setMode(SaveStatus::MODE_SAVE_LOADED);
            else save_status->setMode(SaveStatus::MODE_NORMAL);
        }

    };




    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void)
    {
        core::Context::getRootContext()->internalData().get_or_create<visual::ImguiClickParamUtils, ImguiClickParamUtilsXML>();

        visual::MenuBar::getMenu().childMenu("File")->addItem(visual::MenuBarItem::SPtr(new FileOpenXML()));
        visual::MenuBar::getMenu().childMenu("File")->addItem(visual::MenuBarItem::SPtr(new FileSaveXML()));
        visual::MenuBar::getMenu().childMenu("File")->addItem(visual::MenuBarItem::SPtr(new FileSaveAsXML()));

        auto &shortcut = visual::MenuBar::getShortCut();

        shortcut[ImGuiKey_S] = []()
        {
            std::string scene = assist::core::helper::FileRepository::getScenePath();
            if (scene.empty()) return;

            if (save_context_model(scene)) {
                save_context_view();
            }
        };


        xml::XMLFactory::add<visual::Backend>(&save, &load);
        xml::XMLFactory::add<visual::BaseCustomGUI>(&save, &load);
        xml::XMLFactory::add<visual::CustomGui>(&save, &load);
    }

}
