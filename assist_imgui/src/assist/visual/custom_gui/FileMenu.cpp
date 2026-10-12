#include <assist/visual/custom_gui/MainMenuBar.h>

#include <assist/core/helper/FileRepository.h>

#include <imfilebrowser.h>

#include <algorithm>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace assist::visual {
namespace {

std::vector<std::string> normalizedExtensions()
{
    auto & actions = MenuBar::fileActions();
    auto extensions = actions.extensions ? actions.extensions() : std::vector<std::string>{};

    for (auto & extension : extensions) {
        if (!extension.empty() && extension.front() != '.')
            extension.insert(extension.begin(), '.');
    }

    extensions.erase(
        std::remove_if(extensions.begin(), extensions.end(),
            [](const std::string & extension) { return extension.empty(); }),
        extensions.end());
    std::sort(extensions.begin(), extensions.end());
    extensions.erase(std::unique(extensions.begin(), extensions.end()), extensions.end());
    return extensions;
}

std::filesystem::path initialDirectory()
{
    const std::filesystem::path scene(core::helper::FileRepository::getScenePath());
    if (!scene.empty()) {
        const auto parent = scene.parent_path();
        if (!parent.empty() && std::filesystem::exists(parent))
            return parent;
    }
    return std::filesystem::current_path();
}

class FileMenuController : public BaseMenuBar,
                           public std::enable_shared_from_this<FileMenuController> {
public:
    FileMenuController()
        : m_openDialog(ImGuiFileBrowserFlags_CloseOnEsc),
          m_saveDialog(ImGuiFileBrowserFlags_EnterNewFilename |
                       ImGuiFileBrowserFlags_CloseOnEsc |
                       ImGuiFileBrowserFlags_CreateNewDir)
    {}

    void draw() override
    {
        auto & actions = MenuBar::fileActions();

        ImGui::BeginDisabled(!actions.open);
        if (ImGui::MenuItem("Open", "Ctrl+O"))
            openDialog();
        ImGui::EndDisabled();

        ImGui::BeginDisabled(!actions.save);
        if (ImGui::MenuItem("Save", "Ctrl+S"))
            save();
        if (ImGui::MenuItem("Save As...", "Ctrl+Shift+S"))
            saveAs();
        ImGui::EndDisabled();
    }

    void update() override
    {
        m_openDialog.Display();
        if (m_openDialog.HasSelected()) {
            const auto filename = m_openDialog.GetSelected().string();
            m_openDialog.ClearSelected();
            m_openDialog.Close();
            auto & actions = MenuBar::fileActions();
            if (actions.open && !filename.empty())
                actions.open(filename);
        }

        m_saveDialog.Display();
        if (m_saveDialog.HasSelected()) {
            auto filename = m_saveDialog.GetSelected();
            m_saveDialog.ClearSelected();
            m_saveDialog.Close();

            const auto extensions = normalizedExtensions();
            if (filename.extension().empty() && !extensions.empty())
                filename += extensions.front();

            auto & actions = MenuBar::fileActions();
            if (actions.save && !filename.empty())
                actions.save(filename.string());
        }
    }

    void save()
    {
        auto & actions = MenuBar::fileActions();
        if (!actions.save)
            return;

        const auto scene = core::helper::FileRepository::getScenePath();
        if (scene.empty()) {
            saveAs();
            return;
        }
        actions.save(scene);
    }

    void saveAs()
    {
        configureDialog(m_saveDialog, "Save Assist file");
        if (!m_saveDialog.IsOpened())
            m_saveDialog.Open();
    }

    void openDialog()
    {
        configureDialog(m_openDialog, "Open Assist file");
        if (!m_openDialog.IsOpened())
            m_openDialog.Open();
    }

private:
    static void configureDialog(ImGui::FileBrowser & dialog, const char * title)
    {
        dialog.SetDirectory(initialDirectory());
        dialog.SetTitle(title);
        const auto extensions = normalizedExtensions();
        if (!extensions.empty())
            dialog.SetTypeFilters(extensions);
    }

    ImGui::FileBrowser m_openDialog;
    ImGui::FileBrowser m_saveDialog;
};

std::weak_ptr<FileMenuController> g_fileMenu;

static void initFileMenu(void);
static void initFileMenu(void)
{
    auto menu = std::make_shared<FileMenuController>();
    g_fileMenu = menu;
    MenuBar::getMenu().childMenu("File")->addItem(menu);

    MenuBar::getShortCut()[ImGuiKey_S] = []() {
        if (auto menu = g_fileMenu.lock())
            menu->save();
    };
}

// Run at shared-library load on MSVC, Apple Clang and GCC alike.
static const bool fileMenuAutoregistered = []() {
    initFileMenu();
    return true;
}();

} // namespace

MenuBar::FileActions & MenuBar::fileActions()
{
    static FileActions actions;
    return actions;
}

} // namespace assist::visual
