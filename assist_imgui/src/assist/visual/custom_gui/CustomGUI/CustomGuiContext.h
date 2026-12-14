#pragma once

#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/visual/custom_gui/PluginGuiCatalog.h>
#include <assist/core/model/Base.h>
#include <assist/visual/window/ImguiWindow.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/visual/log/GuiLogBuffer.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cstring>
#include <cmath>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace assist::visual {

class CustomGuiContext : public visual::BaseCustomGUI {
public:
    typedef std::shared_ptr<CustomGuiContext> SPtr;

    CustomGuiContext()
        : visual::BaseCustomGUI()
        , m_move_custom(nullptr)
        , m_delete_custom(nullptr)
        , m_open_popup(false)
        , m_diagnostics_open(false)
        , m_gui_status_error(false)
    {}

    void openFlow()
    {
        auto * container = core::RootContext::getRootContext()->internalData().get_or_create<CustomGuiContainer>();
        auto * gui = container->createCustomGUI("GuiTextEditor");
        if (!gui)
            return;
        gui->setParam("filename", core::helper::FileRepository::getScenePath());
        gui->setWindowId(getWindowId());
    }

    void openView()
    {
        auto * container = core::RootContext::getRootContext()->internalData().get_or_create<CustomGuiContainer>();
        auto * gui = container->createCustomGUI("GuiTextEditor");
        if (!gui)
            return;
        // Keep this path identical to AssistGuiFileIO::saveView/loadView: the
        // paired viewer state drops the model extension (scene.ts -> .scene.view).
        gui->setParam("filename",
            core::helper::FileRepository::getParentDirectory(core::helper::FileRepository::getScenePath()) +
            "/." + core::helper::FileRepository::fileName_NoExt(core::helper::FileRepository::getScenePath()) + ".view");
        gui->setWindowId(getWindowId());
    }

    void draw(MainWindow * window) override
    {
        ImGui::PushID(this);
        ImGui::BeginChild("MainContextScroll", ImVec2(0, 0), false,
                          ImGuiWindowFlags_HorizontalScrollbar);

        drawHeader();

        // Keep the terminal visible below both columns. Its open/closed state
        // from the previous frame is enough to reserve the right amount of
        // space; the layout adjusts on the frame following a toggle.
        constexpr float diagnosticsBodyHeight = 145.0f;
        const float diagnosticsHeight = ImGui::GetFrameHeightWithSpacing()
            + (m_diagnostics_open
                ? diagnosticsBodyHeight + 2.0f * ImGui::GetStyle().ItemSpacing.y
                : 0.0f);
        const float statusLines = m_gui_status.empty() ? 2.0f : 3.0f;
        const float footerHeight = statusLines * ImGui::GetTextLineHeightWithSpacing()
            + 2.0f * ImGui::GetStyle().ItemSpacing.y;
        const float availableHeight = std::max(
            220.0f,
            ImGui::GetContentRegionAvail().y - diagnosticsHeight - footerHeight);
        const float spacing = ImGui::GetStyle().ItemSpacing.x;
        const float totalWidth = std::max(720.0f, ImGui::GetContentRegionAvail().x);
        const float catalogWidth = std::clamp(totalWidth * 0.36f,
            std::min(300.0f, totalWidth * 0.45f), 440.0f);
        const float runtimeWidth = std::max(1.0f, totalWidth - catalogWidth - spacing);

        // Show the scene description first, followed by the active GUI list
        // and then the window properties, all in the left runtime panel.
        ImGui::BeginChild("RuntimeGuiPanel", ImVec2(runtimeWidth, availableHeight), true,
                          ImGuiWindowFlags_HorizontalScrollbar);
        drawSceneDescription();
        const float activeHeight = std::max(150.0f, ImGui::GetContentRegionAvail().y * 0.46f);
        ImGui::BeginChild("ActiveGuiPanel", ImVec2(0, activeHeight), false,
                          ImGuiWindowFlags_HorizontalScrollbar);
        drawActiveGuis(window);
        ImGui::EndChild();

        handleMovePopup();
        applyPendingDelete();

        ImGui::Separator();
        // Each window's parameters are scaled to the runtime panel width.
        ImGui::BeginChild("WindowPropertiesPanel", ImVec2(0, 0), false,
                          ImGuiWindowFlags_HorizontalScrollbar);
        drawWindows();
        ImGui::EndChild();
        ImGui::EndChild();

        ImGui::SameLine();

        // The right column is only the catalogue. It can advertise GUI classes
        // from manifests even when the corresponding plugin is not loaded yet.
        ImGui::BeginChild("AvailableGuiPanel", ImVec2(catalogWidth, availableHeight), true,
                          ImGuiWindowFlags_HorizontalScrollbar);
        if (auto* created = drawAvailableGuis(window, false)) {
            if (window->viewSplitEnabled()) window->selectTab(created->getName());
        }
        ImGui::EndChild();

        if (!m_gui_status.empty()) {
            const ImVec4 color = m_gui_status_error
                ? ImVec4(0.9f, 0.3f, 0.3f, 1.0f)
                : ImVec4(0.25f, 0.85f, 0.35f, 1.0f);
            ImGui::TextColored(color, "%s", m_gui_status.c_str());
        }

        ImGui::Separator();
        ImGui::TextDisabled("Binary: %s", core::helper::PluginRepository::getBinaryDir().c_str());
        ImGui::TextDisabled("Plugins: %s", core::helper::PluginRepository::getPluginDirPath().c_str());

        // The terminal is deliberately drawn last, outside the two columns,
        // so its child area spans the complete MainContext width.
        drawDiagnostics();

        ImGui::EndChild();
        ImGui::PopID();
    }

    // Reuse the exact catalogue shown in Main context when a split pane has no
    // associated view. Reuse an unassigned instance, otherwise create a new one.
    BaseCustomGUI * drawAvailableGuiSelector(MainWindow * window)
    {
        return drawAvailableGuis(window, true);
    }

    const std::type_info & getTypeInfo() const { return typeid(*this); }

private:
    static std::vector<char> editableBuffer(const std::string & value)
    {
        std::vector<char> buffer(value.size() + 64, 0);
        std::memcpy(buffer.data(), value.c_str(), value.size());
        return buffer;
    }

    void drawHeader()
    {
        ImGui::TextUnformatted("Main context");
        ImGui::SameLine();
        ImGui::TextDisabled("scene and viewer layout");

        ImGui::TextUnformatted("Scene:");
        ImGui::SameLine();
        auto scenePath = editableBuffer(core::helper::FileRepository::getScenePath());
        ImGui::SetNextItemWidth(std::max(160.0f, ImGui::GetContentRegionAvail().x * 0.6f));
        ImGui::InputText("##scene-path", scenePath.data(), scenePath.size(),
                         ImGuiInputTextFlags_ReadOnly | ImGuiInputTextFlags_AutoSelectAll);
        ImGui::SameLine();
        ImGui::TextDisabled("Scheduler %d FPS", core::helper::Scheduler::getFPS());

        const auto & registered = CustomGUIFactory::getEntries();
        if (registered.find("GuiTextEditor") != registered.end()) {
            ImGui::SameLine();
            if (ImGui::SmallButton("Open flow"))
                openFlow();
            ImGui::SameLine();
            if (ImGui::SmallButton("Open view"))
                openView();
        }

        ImGui::Separator();
    }

    bool matchesGuiFilter(const PluginGuiEntry & entry) const
    {
        if (m_gui_filter[0] == '\0')
            return true;

        auto lower = [](std::string value) {
            std::transform(value.begin(), value.end(), value.begin(),
                [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            return value;
        };

        const std::string query = lower(m_gui_filter.data());
        return lower(entry.label).find(query) != std::string::npos ||
               lower(entry.description).find(query) != std::string::npos ||
               lower(entry.plugin).find(query) != std::string::npos ||
               lower(entry.className).find(query) != std::string::npos;
    }

    BaseCustomGUI * drawAvailableGuis(MainWindow * window, bool reuseExisting)
    {
        ImGui::TextUnformatted("Available views");
        ImGui::SameLine();
        ImGui::TextDisabled("double-click to create");
        ImGui::SameLine();
        if (ImGui::SmallButton("Refresh"))
            core::helper::PluginRepository::refreshMetadata();

        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputTextWithHint("##available-view-filter", "Search views...",
                                 m_gui_filter.data(), m_gui_filter.size());
        ImGui::Separator();

        // Merge manifest-advertised GUI classes and already-registered local
        // classes into one uniform catalogue. Whether a plugin is already loaded
        // is deliberately not exposed visually.
        auto entries = PluginGuiCatalog::entries();
        std::set<std::string> manifestClasses;
        for (const auto & entry : entries)
            manifestClasses.insert(entry.className);

        for (const auto & [className, registered] : CustomGUIFactory::getEntries()) {
            if (className == "CustomGuiContext" || manifestClasses.count(className))
                continue;

            PluginGuiEntry local;
            local.className = className;
            local.label = className;
            local.description = registered.getDescription();
            entries.push_back(std::move(local));
        }

        std::sort(entries.begin(), entries.end(), [](const auto & a, const auto & b) {
            if (a.label != b.label)
                return a.label < b.label;
            return a.className < b.className;
        });

        if (entries.empty())
            ImGui::TextDisabled("No view available");

        BaseCustomGUI * selectedGui = nullptr;
        for (const auto & entry : entries) {
            if (!matchesGuiFilter(entry))
                continue;

            ImGui::PushID((entry.plugin + "/" + entry.className).c_str());

            const bool selected = ImGui::Selectable(
                entry.label.c_str(), false,
                ImGuiSelectableFlags_AllowDoubleClick, ImVec2(0, 22));

            if (!entry.description.empty())
                ImGui::TextDisabled("%s", entry.description.c_str());

            if (selected && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                BaseCustomGUI * gui = nullptr;
                bool launched = false;
                const auto registered = CustomGUIFactory::getEntries().find(entry.className);
                if (entry.plugin.empty() && registered != CustomGUIFactory::getEntries().end()
                    && registered->second.isExternal()) {
                    launched = registered->second.launchExternal();
                } else {
                    auto * container = core::RootContext::getRootContext()->internalData()
                        .get_or_create<CustomGuiContainer>();
                    if (reuseExisting) {
                        auto * backend = core::RootContext::getRootContext()->internalData()
                            .get_or_create<Backend>();
                        for (const auto & instance : container->getCustomGui()) {
                            auto * candidate = instance.get();
                            if (!candidate || candidate == this ||
                                candidate->getClassName() != entry.className)
                                continue;
                            auto * owner = candidate->getWindowId()
                                ? backend->getWindow(candidate->getWindowId()) : nullptr;
                            if (!owner && !gui)
                                gui = candidate;
                        }
                    }
                    if (!gui) {
                        if (entry.plugin.empty())
                            gui = container->createCustomGUI(entry.className);
                        else
                            gui = PluginGuiCatalog::create(entry, container, window->getId());
                    }
                    if (gui) gui->setWindowId(window->getId());
                }
                m_gui_status_error = !launched && gui == nullptr;
                m_gui_status = launched ? "Opened " + entry.label
                    : gui ? (reuseExisting ? "Selected " : "Created ") + entry.label
                    : "Unavailable: " + entry.label;
                if (gui)
                    selectedGui = gui;
            }

            ImGui::Spacing();
            ImGui::PopID();
        }
        return selectedGui;
    }

    void drawActiveGuis(MainWindow* window)
    {
        ImGui::TextUnformatted("Active views");
        ImGui::SameLine();
        ImGui::TextDisabled("rename, move or remove");
        ImGui::Separator();

        auto * container = core::RootContext::getRootContext()->internalData().get_or_create<CustomGuiContainer>();
        bool any = false;
        m_open_popup = false;

        for (const auto & guiPtr : container->getCustomGui()) {
            auto * gui = guiPtr.get();
            if (!gui || gui == this)
                continue;
            any = true;
            drawCustomGuiCard(gui, window);
        }

        if (!any)
            ImGui::TextDisabled("No custom view yet. Double-click one on the right.");
    }

    void drawCustomGuiCard(BaseCustomGUI * gui, MainWindow* window)
    {
        ImGui::PushID(gui);
        ImGui::BeginGroup();

        ImGui::TextDisabled("%s", gui->getClassName().c_str());
        if (window->viewSplitEnabled() && gui->getWindowId() == window->getId()) {
            ImGui::SameLine();
            if (ImGui::SmallButton("Show here")) window->selectTab(gui->getName());
            if (ImGui::IsItemHovered())
                ImGui::SetTooltip("Show this GUI in the current split");
        }
        auto name = editableBuffer(gui->getName());
        ImGui::SetNextItemWidth(std::max(140.0f, ImGui::GetContentRegionAvail().x - 190.0f));
        if (ImGui::InputText("##name", name.data(), name.size(), ImGuiInputTextFlags_EnterReturnsTrue))
            gui->setName(name.data());

        ImGui::SameLine();
        auto * backend = core::RootContext::getRootContext()->internalData().get_or_create<Backend>();
        auto * displayWindow = backend->getWindow(gui->getWindowId());
        const std::string windowName = displayWindow ? displayWindow->getName() : std::string("No window");
        if (ImGui::Button((windowName + " ##move").c_str())) {
            m_move_custom = gui;
            m_open_popup = true;
        }

        ImGui::SameLine();
        if (ImGui::SmallButton("Delete"))
            m_delete_custom = gui;

        ImGui::EndGroup();
        ImGui::Separator();
        ImGui::PopID();
    }

    void applyPendingDelete()
    {
        if (!m_delete_custom)
            return;
        auto * container = core::RootContext::getRootContext()->internalData().get_or_create<CustomGuiContainer>();
        if (m_move_custom == m_delete_custom)
            m_move_custom = nullptr;
        container->del_custom_gui(m_delete_custom);
        m_delete_custom = nullptr;
    }

    void handleMovePopup()
    {
        if (m_open_popup)
            ImGui::OpenPopup("MoveToWindow");

        if (!m_move_custom || !ImGui::BeginPopup("MoveToWindow")) {
            if (!m_open_popup)
                m_move_custom = nullptr;
            return;
        }

        auto * backend = core::RootContext::getRootContext()->internalData().get_or_create<Backend>();
        std::vector<MainWindow*> windows;
        backend->getMainWindows(windows);
        const auto currentWindow = m_move_custom->getWindowId();

        for (auto * window : windows) {
            if (!window || window->getId() == currentWindow)
                continue;
            if (ImGui::MenuItem(window->getName().c_str()))
                m_move_custom->setWindowId(window->getId());
        }

        if (ImGui::MenuItem("New window")) {
            auto * target = m_move_custom;
            assist::core::helper::Scheduler::executeLater([target] {
                auto * window = assist::visual::MainWindow::create<assist::visual::ImguiWindow>(
                    ("external_window_" + std::to_string(reinterpret_cast<std::size_t>(target))).c_str(), 25);
                if (!window) {
                    std::cerr << "Cannot create external glfw window" << std::endl;
                    return;
                }
                if (target)
                    target->setWindowId(window->getId());
            });
        }

        ImGui::EndPopup();
    }

    static std::string sceneDescriptionForDisplay(const std::string& source)
    {
        std::istringstream input(source);
        std::string line;
        std::string result;
        while (std::getline(input, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            const auto first = line.find_first_not_of(" \t");
            if (first != std::string::npos) {
                const bool slash = line.compare(first, 2, "//") == 0;
                const bool hash = line[first] == '#';
                if (slash || hash) {
                    const auto prefixEnd = first + (slash ? 2u : 1u);
                    line.erase(first, prefixEnd - first);
                    if (first < line.size() && line[first] == ' ')
                        line.erase(first, 1);
                }
            }
            // Drop leading empty lines and keep intentional line breaks inside.
            if (line.find_first_not_of(" \t") == std::string::npos && result.empty())
                continue;
            result += line;
            result += '\n';
        }
        while (!result.empty() &&
               (result.back() == '\n' || result.back() == '\r' ||
                result.back() == ' ' || result.back() == '\t'))
            result.pop_back();
        return result;
    }

    void drawSceneDescription()
    {
        const auto description = sceneDescriptionForDisplay(
            core::helper::FileRepository::getSceneDescription());
        if (description.empty()) return;

        ImGui::TextUnformatted("Scene description");
        // Plain text; no third-party Markdown renderer or extra plugin needed.
        ImGui::BeginChild("SceneDescription", ImVec2(0.0f, 130.0f), true);
        ImGui::TextWrapped("%s", description.c_str());
        ImGui::EndChild();
        ImGui::Separator();
    }

    static std::string logForDisplay(const std::string & source)
    {
        // ImGui does not interpret terminal escape sequences. Remove CSI
        // colour/control sequences while preserving the original terminal log.
        std::string result;
        result.reserve(source.size());
        for (std::size_t i = 0; i < source.size(); ++i) {
            if (source[i] == '\x1b' && i + 1 < source.size() && source[i + 1] == '[') {
                i += 2;
                while (i < source.size() &&
                       !(source[i] >= '@' && source[i] <= '~'))
                    ++i;
                continue;
            }
            result.push_back(source[i]);
        }
        return result;
    }

    void drawDiagnostics()
    {
        auto & log = GuiLogBuffer::instance();
        ImGui::SetNextItemOpen(false, ImGuiCond_Once);
        m_diagnostics_open = ImGui::CollapsingHeader("Terminal");
        if (!m_diagnostics_open)
            return;

        ImGui::SameLine();
        ImGui::TextDisabled("%zu KiB", (log.size() + 1023u) / 1024u);
        ImGui::SameLine();
        if (log.errorWrites() > 0)
            ImGui::TextColored(ImVec4(0.95f, 0.38f, 0.30f, 1.0f),
                               "error output (%zu)", log.errorWrites());
        else
            ImGui::TextDisabled("no reported error");
        ImGui::SameLine();
        if (ImGui::SmallButton("Copy")) {
            const auto text = log.snapshot();
            ImGui::SetClipboardText(text.c_str());
        }
        ImGui::SameLine();
        if (ImGui::SmallButton("Clear"))
            log.clear();

        const auto text = logForDisplay(log.snapshot());
        ImGui::BeginChild("MainContextDiagnostics", ImVec2(0.0f, 145.0f), true,
                          ImGuiWindowFlags_HorizontalScrollbar);
        if (text.empty())
            ImGui::TextDisabled("Runtime messages and errors will appear here.");
        else
            ImGui::TextUnformatted(text.c_str(), text.c_str() + text.size());
        if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 3.0f)
            ImGui::SetScrollHereY(1.0f);
        ImGui::EndChild();
    }

    void drawWindows()
    {
        ImGui::TextUnformatted("Windows and parameters");
        ImGui::Separator();

        auto * backend = core::RootContext::getRootContext()->internalData().get_or_create<Backend>();
        std::vector<MainWindow*> windows;
        backend->getMainWindows(windows);

        // Stretch columns proportionally to the available panel width:
        // Name 28%, VSync 9%, Hz 13%, and X/Y/W/H 12.5% each.
        // Each window occupies exactly one row, without fixed-width inputs
        // forcing the remaining properties outside the panel.
        if (!ImGui::BeginTable("WindowProperties", 7,
                ImGuiTableFlags_SizingStretchProp |
                ImGuiTableFlags_NoSavedSettings |
                ImGuiTableFlags_BordersInnerV |
                ImGuiTableFlags_RowBg))
            return;

        ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, 2.8f);
        ImGui::TableSetupColumn("VSync", ImGuiTableColumnFlags_WidthStretch, 0.9f);
        ImGui::TableSetupColumn("Hz", ImGuiTableColumnFlags_WidthStretch, 1.3f);
        ImGui::TableSetupColumn("X", ImGuiTableColumnFlags_WidthStretch, 1.25f);
        ImGui::TableSetupColumn("Y", ImGuiTableColumnFlags_WidthStretch, 1.25f);
        ImGui::TableSetupColumn("W", ImGuiTableColumnFlags_WidthStretch, 1.25f);
        ImGui::TableSetupColumn("H", ImGuiTableColumnFlags_WidthStretch, 1.25f);
        ImGui::TableHeadersRow();

        for (auto * window : windows) {
            if (!window)
                continue;

            ImGui::PushID(window);
            ImGui::TableNextRow();

            ImGui::TableSetColumnIndex(0);
            auto name = editableBuffer(window->getName());
            ImGui::SetNextItemWidth(-1.0f);
            if (ImGui::InputText("##Name", name.data(), name.size(),
                                 ImGuiInputTextFlags_EnterReturnsTrue))
                window->setName(name.data());

            ImGui::TableSetColumnIndex(1);
            auto * windowBackend = backend->getBackend();
            bool vsync = windowBackend && windowBackend->getVSync(window);
            if (ImGui::Checkbox("##VSync", &vsync) && windowBackend)
                windowBackend->setVSync(window, vsync);

            // The window API holds the requested period in milliseconds.
            // With VSync enabled, show the monitor refresh instead.
            const double intervalMs = window->getFrequency();
            double frequencyHz = intervalMs > 0.0 ? 1000.0 / intervalMs : 0.0;
            if (vsync && windowBackend)
                frequencyHz = windowBackend->getDisplayRefreshRate(window);

            ImGui::TableSetColumnIndex(2);
            ImGui::BeginDisabled(vsync);
            ImGui::SetNextItemWidth(-1.0f);
            if (ImGui::InputDouble("##Hz", &frequencyHz, 0.0, 0.0, "%.1f",
                                   ImGuiInputTextFlags_EnterReturnsTrue) && !vsync) {
                if (std::isfinite(frequencyHz) && frequencyHz >= 0.0)
                    window->setFrequency(frequencyHz > 0.0 ? 1000.0 / frequencyHz : 0.0);
            }
            ImGui::EndDisabled();

            auto pos = window->getPos();
            ImGui::TableSetColumnIndex(3);
            ImGui::SetNextItemWidth(-1.0f);
            if (ImGui::InputInt("##X", &pos.first, 0, 0,
                                ImGuiInputTextFlags_EnterReturnsTrue))
                window->setPos(pos);

            ImGui::TableSetColumnIndex(4);
            ImGui::SetNextItemWidth(-1.0f);
            if (ImGui::InputInt("##Y", &pos.second, 0, 0,
                                ImGuiInputTextFlags_EnterReturnsTrue))
                window->setPos(pos);

            auto size = window->getSize();
            ImGui::TableSetColumnIndex(5);
            ImGui::SetNextItemWidth(-1.0f);
            if (ImGui::InputInt("##W", &size.first, 0, 0,
                                ImGuiInputTextFlags_EnterReturnsTrue))
                window->setSize(size);

            ImGui::TableSetColumnIndex(6);
            ImGui::SetNextItemWidth(-1.0f);
            if (ImGui::InputInt("##H", &size.second, 0, 0,
                                ImGuiInputTextFlags_EnterReturnsTrue))
                window->setSize(size);
            ImGui::PopID();
        }

        ImGui::EndTable();
    }

    BaseCustomGUI * m_move_custom;
    BaseCustomGUI * m_delete_custom;
    bool m_open_popup;
    bool m_diagnostics_open;
    bool m_gui_status_error;
    std::string m_gui_status;
    std::array<char, 128> m_gui_filter{};
};

} // namespace assist::visual
