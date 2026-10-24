#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/visual/custom_gui/SceneSaveFormat.h>

#include <assist/core/helper/FileRepository.h>

#include <imfilebrowser.h>

#include <algorithm>
#include <cstdio>
#include <system_error>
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
        : m_openDialog(ImGuiFileBrowserFlags_CloseOnEsc)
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

        // Own the Save As dialog in ASSIST. The third-party FileBrowser does
        // not expose its selected filter; the format must not depend on a
        // patched vendor getter or on private ImGui state.
        if (m_openSavePopup) {
            ImGui::OpenPopup("Save Assist file");
            m_openSavePopup = false;
        }
        ImGui::SetNextWindowSize(ImVec2(700.0f, 470.0f), ImGuiCond_Appearing);
        std::filesystem::path selectedPath;
        if (ImGui::BeginPopupModal("Save Assist file", nullptr, ImGuiWindowFlags_NoSavedSettings)) {
            if (ImGui::Button("Up")) {
                const auto parent = m_saveDirectory.parent_path();
                if (!parent.empty() && std::filesystem::exists(parent))
                    m_saveDirectory = parent;
            }
            ImGui::SameLine();
            ImGui::TextUnformatted(m_saveDirectory.string().c_str());

            std::vector<SaveEntry> entries;
            std::error_code ec;
            for (std::filesystem::directory_iterator it(
                     m_saveDirectory,
                     std::filesystem::directory_options::skip_permission_denied, ec), end;
                 !ec && it != end; it.increment(ec)) {
                std::error_code entryError;
                const bool directory = it->is_directory(entryError);
                if (entryError || (!directory && !it->is_regular_file(entryError)))
                    continue;
                if (!entryError)
                    entries.push_back({it->path(), directory});
            }
            std::sort(entries.begin(), entries.end(), [](const SaveEntry & a, const SaveEntry & b) {
                if (a.directory != b.directory)
                    return a.directory;
                return a.path.filename().string() < b.path.filename().string();
            });

            ImGui::BeginChild("##save_files",
                ImVec2(0.0f, -4.2f * ImGui::GetFrameHeightWithSpacing()), true);
            if (ec)
                ImGui::Text("Cannot read folder: %s", ec.message().c_str());
            for (const auto & entry : entries) {
                const std::string label = (entry.directory ? "[D] " : "[F] ") +
                                          entry.path.filename().string();
                if (ImGui::Selectable(label.c_str(), false,
                                      ImGuiSelectableFlags_AllowDoubleClick)) {
                    if (entry.directory) {
                        if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                            m_saveDirectory = entry.path;
                    } else {
                        setFilename(entry.path.filename().string());
                    }
                }
            }
            ImGui::EndChild();

            if (ImGui::Button(m_showNewFolder ? "Hide new folder" : "New folder"))
                m_showNewFolder = !m_showNewFolder;
            if (m_showNewFolder) {
                ImGui::SameLine();
                ImGui::SetNextItemWidth(180.0f);
                ImGui::InputText("##new_folder_name", m_newFolderName, sizeof(m_newFolderName));
                ImGui::SameLine();
                if (ImGui::Button("Create")) {
                    const std::filesystem::path folder(m_newFolderName);
                    if (folder.empty() || folder == "." || folder == ".." ||
                        folder != folder.filename()) {
                        m_saveError = "Invalid directory name";
                    } else {
                        std::error_code createError;
                        std::filesystem::create_directory(m_saveDirectory / folder, createError);
                        m_saveError = createError ? createError.message() : std::string{};
                        if (!createError)
                            m_newFolderName[0] = '\0';
                    }
                }
            }

            ImGui::SetNextItemWidth(-170.0f);
            if (ImGui::InputText("Filename", m_filename, sizeof(m_filename))) {
                // Editing a supported suffix selects the corresponding format.
                const auto typed = std::filesystem::path(m_filename).extension().string();
                const auto extensions = normalizedExtensions();
                if (std::find(extensions.begin(), extensions.end(), typed) != extensions.end())
                    m_saveExtension = typed;
            }
            ImGui::SameLine();
            ImGui::SetNextItemWidth(155.0f);
            const auto extensions = normalizedExtensions();
            if (ImGui::BeginCombo("##save_format",
                                  m_saveExtension.empty() ? "Format" : m_saveExtension.c_str())) {
                for (const auto & extension : extensions) {
                    if (ImGui::Selectable(extension.c_str(), m_saveExtension == extension)) {
                        m_saveExtension = extension;
                        // Choosing a filter AFTER typing a suffix changes it here,
                        // in this same dialog; typing a suffix later overrides it.
                        auto name = std::filesystem::path(m_filename).filename();
                        if (!name.empty()) {
                            name.replace_extension(extension);
                            setFilename(name.string());
                        }
                    }
                }
                ImGui::EndCombo();
            }
            if (!m_saveError.empty())
                ImGui::TextUnformatted(m_saveError.c_str());

            ImGui::BeginDisabled(m_filename[0] == '\0');
            if (ImGui::Button("Save")) {
                auto name = std::filesystem::path(m_filename).filename();
                name = sceneSaveAsTarget(name, extensions, m_saveExtension, false);
                if (!name.empty())
                    selectedPath = m_saveDirectory / name;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndDisabled();
            ImGui::SameLine();
            if (ImGui::Button("Cancel"))
                ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }
        if (!selectedPath.empty()) {
            auto & actions = MenuBar::fileActions();
            if (actions.save)
                actions.save(selectedPath.string());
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
        if (ImGui::IsPopupOpen("Save Assist file") || m_openSavePopup)
            return;

        const auto extensions = normalizedExtensions();
        const std::filesystem::path scene(core::helper::FileRepository::getScenePath());
        const auto activeExtension = scene.extension().string();
        if (std::find(extensions.begin(), extensions.end(), activeExtension) != extensions.end())
            m_saveExtension = activeExtension;
        else if (std::find(extensions.begin(), extensions.end(), ".ts") != extensions.end())
            m_saveExtension = ".ts";
        else
            m_saveExtension = extensions.empty() ? std::string{} : extensions.front();

        m_saveDirectory = initialDirectory();
        setFilename(scene.filename().empty()
            ? std::string("Untitled") + m_saveExtension : scene.filename().string());
        m_showNewFolder = false;
        m_newFolderName[0] = '\0';
        m_saveError.clear();
        m_openSavePopup = true;
    }

    void openDialog()
    {
        m_openDialog.SetDirectory(initialDirectory());
        m_openDialog.SetTitle("Open Assist file");
        const auto extensions = normalizedExtensions();
        if (!extensions.empty())
            m_openDialog.SetTypeFilters(extensions);
        if (!m_openDialog.IsOpened())
            m_openDialog.Open();
    }

private:
    struct SaveEntry {
        std::filesystem::path path;
        bool directory;
    };

    void setFilename(const std::string & value)
    {
        std::snprintf(m_filename, sizeof(m_filename), "%s", value.c_str());
        const auto typed = std::filesystem::path(m_filename).extension().string();
        const auto extensions = normalizedExtensions();
        if (std::find(extensions.begin(), extensions.end(), typed) != extensions.end())
            m_saveExtension = typed;
    }

    ImGui::FileBrowser m_openDialog;
    std::filesystem::path m_saveDirectory;
    std::string m_saveExtension;
    std::string m_saveError;
    char m_filename[1024]{};
    char m_newFolderName[256]{};
    bool m_showNewFolder = false;
    bool m_openSavePopup = false;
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
