#include <assist/xml/XMLFactory.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/visual/custom_gui/MainMenuBar.h>
#include <fstream>
#include <assist/xml/XML_Backend.h>
#include <assist/xml/XML_BaseCustomGUI.h>
#include <assist/xml/XML_CustomGUI.h>
#include <assist/xml/XML_WidgetInspector.h>
#include <assist/xml/SaveStatus.h>

namespace assist::xml::imgui
{



    class FileOpenXML : public visual::MenuBarItem
    {
    public:
        FileOpenXML()
        : visual::MenuBarItem("Open Xml")
//        , m_rememberPath(true)
        {
//            loadLastFolder();
        }

        void update() override
        {
            m_openFileDialog.Display();



            if (m_openFileDialog.HasSelected())
            {

                std::string selectedFile = m_openFileDialog.GetSelected().string();
                assist::xml::XmlLoader::load_document(selectedFile);

//                RootTreeElement::SPtr loaded =
//                if (!loaded)
//                {
//                    std::cerr << "Cannot read flow file: " << selectedFile << std::endl;
//                    return;
//                }

//                bool success = assist::xml::XMLLoadFactory::invoke(assist::core::Context::getRootContext(), loaded.get());

//                if (success)
//                {
//                    assist::core::helper::FileRepository::setScenePath(selectedFile);
//                    if (m_rememberPath)
//                    {
//                        saveLastFolder(m_openFileDialog.GetPwd());
//                    }
//                }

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
//        bool m_rememberPath;

//        void loadLastFolder()
//        {
//            std::ifstream file("last_folder.txt");
//            if (file.is_open())
//            {
//                std::getline(file, m_lastFolder);
//                file.close();
//            }
//        }

//        void saveLastFolder(const std::string &folder)
//        {
//            std::ofstream file("last_folder.txt");
//            if (file.is_open())
//            {
//                file << folder;
//                file.close();
//            }
//        }
    };

    class FileSaveXML : public visual::MenuBarItem
    {
    public:
        FileSaveXML()
            : visual::MenuBarItem("Save Xml") {}

        void select() override
        {
            std::string scene = assist::core::helper::FileRepository::getScenePath();
            assist::xml::XmlLoader::save_document(scene);
//            if (!scene.empty()) {
//                if (save_context_model(scene))
//                    save_context_view();
//            }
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
//                std::string scene = assist::core::helper::FileRepository::getScenePath();
                assist::xml::XmlLoader::save_document(scene);

//                if (!scene.empty())
//                {
//                    if (save_context_model(scene)) {
//                        save_context_view();

//                    }
//                }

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
            if (! save_status) return ImVec4(10,10,10,255);

            if (save_status->getMode() == SaveStatus::MODE_XML_LOADED) return ImVec4(100,100,0,255);
            else if (save_status->getMode() == SaveStatus::MODE_FORCE_SAVE) return ImVec4(0,255,0,255);
            else if (save_status->getMode() == SaveStatus::MODE_FORCE_NOSAVE) return ImVec4(255,0,0,255);
            else return ImVec4(255,255,255,255);
        }

        void change_mode(core::BaseData * d) override {
            d->internalData().get_or_create<SaveStatus>()->change_mode();
        }

    };



//    static bool load_context_model(RootTreeElement::SPtr root) {

//    //    assist::core::helper::FileRepository::setScenePath(filename);

//        assist::core::Context::getRootContext()->clear();

//        bool success = XMLLoadFactory::invoke(assist::core::Context::getRootContext(),root.get());

//        if (! success) {
//            std::cerr << "Context not loaded" << std::endl;
//            return false;
//        }

//        root->load_connections();

//        //Last pass to initialize the datas
//        // initializeDataFromXML(rootElement);
//        assist::core::Context::getRootContext()->initContext();

//        return true;
//    }


//    static RootTreeElement::SPtr save_context_model() {


    static bool load_view_model(RootTreeElement::SPtr root) {
        return assist::xml::XMLLoadFactory::invoke(&assist::core::Context::getRootContext()->internalData(),root.get());
    }

    static RootTreeElement::SPtr save_view_model() {
        RootTreeElement::SPtr view = RootTreeElement::create("View"); // first level (i.e. Factory) will be ignored when save document
        bool saved_view = assist::xml::XMLSaveFactory::invoke(&assist::core::Context::getRootContext()->internalData(), view.get());
        if (!saved_view) {
            std::cerr << "Cannot save View Context" << std::endl;
            return NULL;
        }
        return view;
    }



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
            XmlLoader::save_document(scene);
        };

        const std::string & scene = core::helper::FileRepository::getScenePath();
        XmlLoader::add_loader("view",&load_view_model,&save_view_model,".flow.view",true)->load(scene);
    }

}
