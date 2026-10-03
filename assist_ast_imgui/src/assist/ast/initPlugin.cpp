#include <assist/ast/AstFactory.h>
#include <assist/ast/AstParser.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/ast/AstSaveStatus.h>

namespace assist::xml::imgui {

    class FileOpen : public visual::MenuBarItem {
    public:
        FileOpen()
        : visual::MenuBarItem("Open") {}

        void update() override {
            m_openFileDialog.Display();

            if (m_openFileDialog.HasSelected()) {
                std::string filename = m_openFileDialog.GetSelected().string();
                ast::AstParserRegistry::load(filename);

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
            ast::AstParserRegistry::save(scene);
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
                ast::AstParserRegistry::save(scene);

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
            if (!d) return ImVec4(0.5f,0.5f,0.5f,1.f);
            switch (ast::AstSaveStatus::effectiveDecision(d)) {
            case ast::AstSaveStatus::Decision::EXCLUDE: return ImVec4(0.85f,0.2f,0.2f,1.f);
            case ast::AstSaveStatus::Decision::LOADED: return ImVec4(1.f,0.55f,0.1f,1.f);
            case ast::AstSaveStatus::Decision::OMIT: return ImVec4(0.5f,0.5f,0.5f,1.f);
            case ast::AstSaveStatus::Decision::CURRENT:
                if (auto * status = d->internalData().get<ast::AstSaveStatus>();
                    status && status->getMode() == ast::AstSaveStatus::MODE_FORCE_SAVE)
                    return ImVec4(0.2f,0.78f,0.32f,1.f);
                return ImVec4(0.25f,0.5f,1.f,1.f);
            }
            return ImVec4(0.5f,0.5f,0.5f,1.f);
        }

        void change_mode(core::BaseData * d) override {
            if (auto s = d->internalData().get_or_create<ast::AstSaveStatus>())
                s->change_mode();
        }
    };


    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        core::RootContext::getRootContext()->internalData().get_or_create<visual::ImguiClickParamUtils, ImguiClickParamUtilsImgui>();

        visual::MenuBar::getMenu().childMenu("File")->addItem(visual::MenuBarItem::SPtr(new FileOpen()));
        visual::MenuBar::getMenu().childMenu("File")->addItem(visual::MenuBarItem::SPtr(new FileSave()));
        visual::MenuBar::getMenu().childMenu("File")->addItem(visual::MenuBarItem::SPtr(new FileSaveAs()));

        visual::MenuBar::getShortCut()[ImGuiKey_S] = []() {
            std::string scene = assist::core::helper::FileRepository::getScenePath();
            if (scene.empty()) return;
            ast::AstParserRegistry::save(scene);
        };

        // XmlLoader::add_loader("view",&load_view_model,&save_view_model,".flow.view",true,false);
    }

}
