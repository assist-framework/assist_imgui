#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/visual/custom_gui/CustomGUI/CustomGuiContext.h>
#include <assist/visual/custom_gui/PluginGuiCatalog.h>
#include <assist/visual/Utils.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/helper/PluginRepository.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cfloat>
#include <cstdlib>
#include <filesystem>
#include <set>
#include <string>
#include <vector>

namespace assist::visual {

// Share the registry with executables and plugins that link to assist_imgui.
SubMenuBar & MenuBar::getMenu() {
    static SubMenuBar menu;
    return menu;
}

std::map<ImGuiKey, std::function<void()>> & MenuBar::getShortCut() {
    static std::map<ImGuiKey, std::function<void()>> shortcuts;
    return shortcuts;
}

std::shared_ptr<VideoRecorder>& VideoRecorder::instance() {
    static std::shared_ptr<VideoRecorder> recorder;
    return recorder;
}

MenuBar::RecordingSettings& MenuBar::recordingSettings() {
    static RecordingSettings settings;
    return settings;
}

namespace {
std::vector<MainWindow*> recordingWindows(std::set<std::size_t>& selected) {
    std::vector<MainWindow*> windows;
    MainWindow::getBackend()->getMainWindows(windows);
    windows.erase(std::remove_if(windows.begin(), windows.end(), [](MainWindow* window) {
        return !dynamic_cast<BaseImguiWindow*>(window) || window->want_to_close();
    }), windows.end());
    std::sort(windows.begin(), windows.end(), [](MainWindow* a, MainWindow* b) {
        const auto aName = a->getName();
        const auto bName = b->getName();
        return aName != bName ? aName < bName : a->getId() < b->getId();
    });
    for (auto id = selected.begin(); id != selected.end();) {
        const bool exists = std::any_of(windows.begin(), windows.end(), [id](MainWindow* window) {
            return window->getId() == *id;
        });
        if (exists) ++id;
        else id = selected.erase(id);
    }
    return windows;
}

std::string recordingWindowLabel(MainWindow& window, CustomGuiContainer& gui) {
    auto label = window.getName();
    bool first = true;
    for (const auto& panel : gui.getCustomGui()) {
        if (panel->getWindowId() != window.getId())
            continue;
        label += (first ? " - " : ", ") + panel->getName();
        first = false;
    }
    return label;
}

// Width presets preserve the current window aspect ratio. Custom values
// use the same bounded range as the capture backend.
static bool draw_capture_width(int& width) {
    const int choices[] = {0, 1920, 2560, 3840, 7680};
    const char* labels[] = {"Native", "1920 px", "2560 px", "3840 px (4K width)", "7680 px (8K width)"};
    bool changed = false;
    const std::string preview = width == 0 ? "Native" : std::to_string(width) + " px";
    if (ImGui::BeginCombo("Output width", preview.c_str())) {
        for (int i = 0; i < 5; ++i) {
            if (ImGui::Selectable(labels[i], width == choices[i])) {
                width = choices[i];
                changed = true;
            }
        }
        ImGui::EndCombo();
    }
    if (ImGui::InputInt("Custom width (0 = native)", &width, 0)) {
        width = width <= 0 ? 0 : std::clamp(width, 320, 8192);
        changed = true;
    }
    ImGui::TextUnformatted("Height follows the window aspect ratio.");
    return changed;
}
}

void MenuBar::draw_record_button() {
    auto& recorder = VideoRecorder::instance();
    auto& settings = recordingSettings();
    const bool active = recorder->recording();
    auto* currentWindow = MainWindow::getActiveWindow();
    const ImVec2 pos = ImGui::GetCursorScreenPos();
    if (ImGui::Button("##RecordVideo", ImVec2(20, 20))) {
        if (active) recorder->stop();
        else {
            auto windows = recordingWindows(settings.windows);
            windows.erase(std::remove_if(windows.begin(), windows.end(), [&](MainWindow* window) {
                return !settings.windows.count(window->getId());
            }), windows.end());
            if (windows.empty() && currentWindow)
                windows.push_back(currentWindow);
            recorder->start(windows, core::helper::FileRepository::getScenePath(),
                            settings.fps, settings.quality, settings.outputWidth);
        }
    }
    const ImU32 red = IM_COL32(235, 40, 40, 255);
    if (active) ImGui::GetWindowDrawList()->AddRectFilled(pos + ImVec2(5, 5), pos + ImVec2(15, 15), red);
    else ImGui::GetWindowDrawList()->AddCircleFilled(pos + ImVec2(10, 10), 6, red);
    if (ImGui::IsItemHovered()) {
        ImGui::BeginTooltip();
        ImGui::TextUnformatted(active ? "Stop video recording" : "Record video");
        ImGui::TextUnformatted("Right-click: recording settings");
        if (!recorder->status().empty()) ImGui::TextUnformatted(recorder->status().c_str());
        ImGui::EndTooltip();
    }
    if (ImGui::BeginPopupContextItem("VideoRecordingSettings", ImGuiPopupFlags_MouseButtonRight)) {
        ImGui::TextUnformatted("Windows to record");
        ImGui::BeginDisabled(recorder->recording());
        auto* gui = core::RootContext::getRootContext()->internalData().get_or_create<CustomGuiContainer>();
        for (auto* window : recordingWindows(settings.windows)) {
            const auto id = window->getId();
            bool selected = active ? recorder->records(window) : settings.windows.count(id) != 0;
            auto label = recordingWindowLabel(*window, *gui);
            if (window == currentWindow)
                label += " (this window)";
            ImGui::PushID(window);
            if (ImGui::Checkbox(label.c_str(), &selected)) {
                if (selected) settings.windows.insert(id);
                else settings.windows.erase(id);
            }
            ImGui::PopID();
        }
        ImGui::TextUnformatted("No selection records the window with the button.");
        ImGui::Separator();
        ImGui::SliderInt("Frames per second", &settings.fps, 1, 120);
        ImGui::SliderInt("CRF (lower = better)", &settings.quality, 0, 51);
        draw_capture_width(settings.outputWidth);
        ImGui::EndDisabled();
        ImGui::TextUnformatted("One MP4 next to the scene. Closing a selected window or changing its output size stops recording.");
        if (!recorder->status().empty()) ImGui::TextWrapped("%s", recorder->status().c_str());
        ImGui::EndPopup();
    }

    ImGui::GetIO().MouseDrawCursor = recorder->records(currentWindow);
}

void MenuBar::draw_screenshot_button() {
    const ImVec2 pos = ImGui::GetCursorScreenPos();

    const bool clicked =
        ImGui::Button("##Screenshot", ImVec2(20, 20));

    auto* draw = ImGui::GetWindowDrawList();

    const ImU32 color =
        IM_COL32(220, 220, 220, 255);

    draw->AddRect(pos + ImVec2(4, 7),pos + ImVec2(16, 15),color,2.0f,0,1.5f);
    draw->AddRectFilled(pos + ImVec2(7, 5),pos + ImVec2(12, 8),color,1.0f);
    draw->AddCircle(pos + ImVec2(10, 11),2.5f,color,0,1.5f);

    auto* window = MainWindow::getActiveWindow();
    if (ImGui::IsItemHovered()) {
        ImGui::BeginTooltip();
        ImGui::TextUnformatted("Save screenshot next to the scene");
        ImGui::TextUnformatted("Right-click: screenshot resolution");
        if (window && !window->screenshotStatus().empty())
            ImGui::TextUnformatted(window->screenshotStatus().c_str());
        ImGui::EndTooltip();
    }
    if (window && ImGui::BeginPopupContextItem("ScreenshotSettings", ImGuiPopupFlags_MouseButtonRight)) {
        int width = window->getScreenshotWidth();
        if (draw_capture_width(width)) window->setScreenshotWidth(width);
        if (!window->screenshotStatus().empty())
            ImGui::TextWrapped("%s", window->screenshotStatus().c_str());
        ImGui::EndPopup();
    }

    if (!clicked || !window || window->screenshotPending())
        return;

    std::filesystem::path scene(
        core::helper::FileRepository::getScenePath());

    const auto directory =
        scene.empty()
            ? std::filesystem::current_path()
            : scene.parent_path();

    const std::string stem =
        scene.empty()
            ? "assist"
            : scene.stem().string();

    for (unsigned i = 1; i != 10000; ++i) {
        const auto output =
            directory /
            (stem + "_screenshot_" + std::to_string(i) + ".bmp");

        if (!std::filesystem::exists(output)) {
            window->requestScreenshot(output.string());

            break;
        }
    }
}

void MenuBar::draw_split_view_button(MainWindow* window) {
    const bool enabled = window && window->supportsViewSplit();
    const bool canSplit = enabled && window->viewPaneCount() < 128;
    for (const bool sideBySide : {true, false}) {
        if (!sideBySide) ImGui::SameLine();
        const ImVec2 pos = ImGui::GetCursorScreenPos();
        ImGui::BeginDisabled(!enabled);
        const bool clicked = ImGui::Button(sideBySide ? "##SplitLeftRight" : "##SplitTopBottom", ImVec2(20, 20));
        const bool unsplit = enabled && ImGui::IsItemClicked(ImGuiMouseButton_Right);
        auto* draw = ImGui::GetWindowDrawList();
        const ImU32 color = ImGui::GetColorU32(ImGuiCol_Text);
        draw->AddRect(pos + ImVec2(3.5f, 4.5f), pos + ImVec2(16.5f, 15.5f), color, 1.5f, 0, 1.4f);
        draw->AddLine(pos + (sideBySide ? ImVec2(10, 5) : ImVec2(4, 10)),
                      pos + (sideBySide ? ImVec2(10, 15) : ImVec2(16, 10)), color, 1.4f);
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("%s\nRight-click: unsplit active view", sideBySide ? "Split active view: left / right" : "Split active view: top / bottom");
            // A quick pass over the toolbar must not flash the blue split guide.
            // NoSharedDelay restarts the timer when moving between the two icons.
            if (!clicked && !unsplit && canSplit &&
                ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal |
                                     ImGuiHoveredFlags_NoSharedDelay))
                window->previewViewSplit(window->activeViewPane(), sideBySide);
        }
        ImGui::EndDisabled();
        if (unsplit) window->removeViewPane(window->activeViewPane());
        else if (clicked && canSplit) window->splitViewPane(window->activeViewPane(), sideBySide);
    }
    ImGui::SameLine();
    ImGui::BeginDisabled(!enabled);
    const ImVec2 pos = ImGui::GetCursorScreenPos();
    if (ImGui::Button("##ViewHome", ImVec2(20, 20)) && enabled)
        window->selectViewPane(window->activeViewPane(), {});
    auto* draw = ImGui::GetWindowDrawList();
    const auto color = ImGui::GetColorU32(ImGuiCol_Text);
    draw->AddLine(pos + ImVec2(3, 10), pos + ImVec2(10, 4), color, 1.5f);
    draw->AddLine(pos + ImVec2(10, 4), pos + ImVec2(17, 10), color, 1.5f);
    draw->AddRect(pos + ImVec2(5, 10), pos + ImVec2(15, 17), color, 0, 0, 1.5f);
    draw->AddRect(pos + ImVec2(9, 12), pos + ImVec2(12, 17), color);
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Home: MainContext in active view");
    ImGui::EndDisabled();
}

void MenuBar::draw_view_menu(MainWindow* window) {
    auto* container = core::RootContext::getRootContext()->internalData()
        .get_or_create<CustomGuiContainer>();
    const bool canSplit = window && window->supportsViewSplit();
    std::function<void()> layoutChange;
    if (ImGui::BeginMenu("View")) {
        auto* editor = container->getContext();
        const bool editorVisible = editor && editor->getWindowId() != 0;
        if (ImGui::MenuItem(editorVisible ? "Hide Window Editor" : "Show Window Editor",
                            nullptr, false, editor && window)) {
            editor->setWindowId(editorVisible ? 0 : window->getId());
            if (!editorVisible) window->selectTab(editor->getName());
        }
        if (ImGui::MenuItem("New window", nullptr, false,
                            MainWindow::getBackend()->getBackend() != nullptr)) {
            core::helper::Scheduler::executeLater([] {
                if (!MainWindow::create<ImguiWindow>("Assist", 25))
                    std::cerr << "Cannot create Assist window" << std::endl;
            });
        }

        ImGui::Separator();
        const bool split = canSplit && window->viewSplitEnabled();
        if (ImGui::MenuItem("Single view", nullptr, !split, canSplit))
            layoutChange = [window] { window->setViewSplitEnabled(false); };
        const auto splitChoices = [&](std::size_t pane) {
            for (const bool sideBySide : {true, false}) {
                const bool clicked = ImGui::MenuItem(sideBySide ? "Split left / right" : "Split top / bottom",
                                                     nullptr, false, canSplit && window->viewPaneCount() < 128);
                if (clicked)
                    layoutChange = [window, pane, sideBySide] { window->splitViewPane(pane, sideBySide); };
                else if (canSplit && ImGui::IsItemHovered()) window->previewViewSplit(pane, sideBySide);
            }
        };
        splitChoices(window ? window->activeViewPane() : 0);

        if (canSplit && window->viewSplitEnabled()) {
            ImGui::Separator();
            const auto drawGuiChoices = [&](std::size_t pane) {
                ImGui::PushID(static_cast<int>(pane));
                const auto selected = window->viewPaneName(pane);
                bool hasViews = false;
                for (const auto& view : container->getCustomGui()) {
                    if (view->getWindowId() != window->getId()) continue;
                    hasViews = true;
                    ImGui::PushID(view.get());
                    if (ImGui::MenuItem(view->getName().c_str(), nullptr, view->getName() == selected))
                        window->selectViewPane(pane, view->getName());
                    ImGui::PopID();
                }
                if (!hasViews) ImGui::TextDisabled("No open views");
                ImGui::PopID();
            };
            for (std::size_t pane = 0; pane < window->viewPaneCount(); ++pane) {
                const auto guiName = window->viewPaneName(pane);
                const std::string label = "View " + std::to_string(pane + 1)
                    + (pane == window->activeViewPane() ? " *" : "")
                    + " - " + (guiName.empty() ? "MainContext" : guiName)
                    + "###ViewPane" + std::to_string(pane);
                if (ImGui::BeginMenu(label.c_str())) {
                    drawGuiChoices(pane);
                    ImGui::Separator();
                    splitChoices(pane);
                    if (ImGui::MenuItem("Remove this view"))
                        layoutChange = [window, pane] { window->removeViewPane(pane); };
                    ImGui::EndMenu();
                }
            }
        }
        ImGui::EndMenu();
    }
    if (layoutChange) layoutChange();
}

namespace {

using core::helper::PluginMetadata;

const std::vector<std::string> & metadataSection(
    const PluginMetadata & metadata, const std::string & name)
{
    static const std::vector<std::string> empty;
    const auto it = metadata.find(name);
    return it == metadata.end() ? empty : it->second;
}

std::string firstMetadata(
    const PluginMetadata & metadata,
    const std::string & name,
    const std::string & fallback = {})
{
    const auto & values = metadataSection(metadata, name);
    return values.empty() ? fallback : values.front();
}

bool pluginNamedColor(std::string name, ImU32 & color)
{
    std::transform(name.begin(), name.end(), name.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    if (name == "white")      color = IM_COL32(235, 235, 235, 255);
    else if (name == "lightgray" || name == "light-grey" || name == "light-gray") color = IM_COL32(195, 195, 195, 255);
    else if (name == "gray" || name == "grey")            color = IM_COL32(140, 140, 140, 255);
    else if (name == "darkgray" || name == "dark-grey" || name == "dark-gray")   color = IM_COL32(72, 78, 88, 255);
    else if (name == "blue")       color = IM_COL32(75, 145, 245, 255);
    else if (name == "lightblue")  color = IM_COL32(115, 190, 255, 255);
    else if (name == "cyan")       color = IM_COL32(65, 205, 220, 255);
    else if (name == "green")      color = IM_COL32(95, 200, 135, 255);
    else if (name == "orange")     color = IM_COL32(250, 165, 70, 255);
    else if (name == "yellow")     color = IM_COL32(245, 210, 75, 255);
    else if (name == "red")        color = IM_COL32(235, 90, 90, 255);
    else if (name == "purple")     color = IM_COL32(180, 125, 235, 255);
    else if (name == "black")      color = IM_COL32(30, 32, 36, 255);
    else
        return false;

    return true;
}

std::vector<std::string> pluginIconTokens(const std::string & raw)
{
    std::vector<std::string> tokens;
    std::size_t pos = 0;
    while (pos < raw.size()) {
        while (pos < raw.size() && std::isspace(static_cast<unsigned char>(raw[pos])))
            ++pos;
        if (pos == raw.size())
            break;

        const std::size_t begin = pos;
        while (pos < raw.size() && !std::isspace(static_cast<unsigned char>(raw[pos])))
            ++pos;
        tokens.emplace_back(raw.substr(begin, pos - begin));
    }

    // Keep compatibility with early generated manifests which could still
    // contain "icon=<primitive>" as the first token.
    if (!tokens.empty() && tokens.front().rfind("icon=", 0) == 0)
        tokens.front().erase(0, 5);

    return tokens;
}

bool parseFloatToken(const std::string & token, float & value)
{
    char * end = nullptr;
    value = std::strtof(token.c_str(), &end);
    return end != token.c_str() && end != nullptr && *end == '\0';
}

bool parseIntToken(const std::string & token, int & value)
{
    char * end = nullptr;
    const long parsed = std::strtol(token.c_str(), &end, 10);
    if (end == token.c_str() || end == nullptr || *end != '\0')
        return false;
    value = static_cast<int>(parsed);
    return true;
}

struct ParsedPluginColor {
    ImU32 value = IM_COL32(220, 220, 220, 255);
    std::size_t next = 0;
};

ParsedPluginColor pluginColor(const std::vector<std::string> & tokens, std::size_t index)
{
    ParsedPluginColor result;
    result.next = index;
    if (index >= tokens.size())
        return result;

    if (pluginNamedColor(tokens[index], result.value)) {
        result.next = index + 1;
        return result;
    }

    int r = 0, g = 0, b = 0, a = 255;
    if (index + 2 >= tokens.size() ||
        !parseIntToken(tokens[index], r) ||
        !parseIntToken(tokens[index + 1], g) ||
        !parseIntToken(tokens[index + 2], b))
        return result;

    result.next = index + 3;
    int parsedAlpha = 255;
    if (result.next < tokens.size() && parseIntToken(tokens[result.next], parsedAlpha)) {
        a = parsedAlpha;
        ++result.next;
    }

    const auto clamp = [](int value) { return std::clamp(value, 0, 255); };
    result.value = IM_COL32(clamp(r), clamp(g), clamp(b), clamp(a));
    return result;
}

ImVec2 pluginIconPoint(const ImVec2 & origin, float size, float x, float y)
{
    return origin + ImVec2(size * x / 512.0f, size * y / 512.0f);
}

void drawDefaultPluginIcon(const ImVec2 & origin, float size, bool viewPlugin)
{
    auto * draw = ImGui::GetWindowDrawList();
    const ImU32 color = IM_COL32(160, 160, 160, 255);

    draw->AddRect(origin + ImVec2(4, 4), origin + ImVec2(size - 4, size - 4),
                  color, 5.0f, 0, 1.5f);

    if (viewPlugin) {
        const ImVec2 center = origin + ImVec2(size * .5f, size * .5f);
        draw->AddCircle(center, size * .18f, color, 0, 1.5f);
        draw->AddCircleFilled(center, size * .055f, color);
    } else {
        draw->AddLine(origin + ImVec2(10, size * .5f),
                      origin + ImVec2(size - 10, size * .5f),
                      color, 1.5f);
    }
}

bool drawPluginIconPrimitive(const std::string & raw, const ImVec2 & origin, float size)
{
    auto * draw = ImGui::GetWindowDrawList();
    const auto tokens = pluginIconTokens(raw);
    if (tokens.empty())
        return false;

    const auto & primitive = tokens.front();

    if (primitive == "line") {
        float x1, y1, x2, y2;
        if (tokens.size() < 5 ||
            !parseFloatToken(tokens[1], x1) || !parseFloatToken(tokens[2], y1) ||
            !parseFloatToken(tokens[3], x2) || !parseFloatToken(tokens[4], y2))
            return false;

        float thickness = 2.0f;
        std::size_t colorIndex = 5;
        float parsedThickness = 0.0f;
        if (colorIndex < tokens.size() && parseFloatToken(tokens[colorIndex], parsedThickness)) {
            thickness = parsedThickness;
            ++colorIndex;
        }

        draw->AddLine(pluginIconPoint(origin,size,x1,y1),
                      pluginIconPoint(origin,size,x2,y2),
                      pluginColor(tokens, colorIndex).value,
                      std::max(1.0f, thickness * size / 512.0f));
        return true;
    }

    if (primitive == "circle" || primitive == "sphere") {
        float x, y, radius;
        if (tokens.size() < 4 ||
            !parseFloatToken(tokens[1], x) || !parseFloatToken(tokens[2], y) ||
            !parseFloatToken(tokens[3], radius))
            return false;

        float thickness = 2.0f;
        std::size_t colorIndex = 4;
        float parsedThickness = 0.0f;
        if (colorIndex < tokens.size() && parseFloatToken(tokens[colorIndex], parsedThickness)) {
            thickness = parsedThickness;
            ++colorIndex;
        }

        draw->AddCircle(pluginIconPoint(origin,size,x,y),
                        radius * size / 512.0f,
                        pluginColor(tokens, colorIndex).value, 0,
                        std::max(1.0f, thickness * size / 512.0f));
        return true;
    }

    if (primitive == "circle-filled" || primitive == "sphere-filled") {
        float x, y, radius;
        if (tokens.size() < 4 ||
            !parseFloatToken(tokens[1], x) || !parseFloatToken(tokens[2], y) ||
            !parseFloatToken(tokens[3], radius))
            return false;

        draw->AddCircleFilled(pluginIconPoint(origin,size,x,y),
                              radius * size / 512.0f,
                              pluginColor(tokens, 4).value);
        return true;
    }

    if (primitive == "rect" || primitive == "rect-filled") {
        float x1, y1, x2, y2;
        if (tokens.size() < 5 ||
            !parseFloatToken(tokens[1], x1) || !parseFloatToken(tokens[2], y1) ||
            !parseFloatToken(tokens[3], x2) || !parseFloatToken(tokens[4], y2))
            return false;

        if (primitive == "rect-filled") {
            draw->AddRectFilled(pluginIconPoint(origin,size,x1,y1),
                                pluginIconPoint(origin,size,x2,y2),
                                pluginColor(tokens, 5).value);
        } else {
            float thickness = 2.0f;
            std::size_t colorIndex = 5;
            float parsedThickness = 0.0f;
            if (colorIndex < tokens.size() && parseFloatToken(tokens[colorIndex], parsedThickness)) {
                thickness = parsedThickness;
                ++colorIndex;
            }

            draw->AddRect(pluginIconPoint(origin,size,x1,y1),
                          pluginIconPoint(origin,size,x2,y2),
                          pluginColor(tokens, colorIndex).value, 0.0f, 0,
                          std::max(1.0f, thickness * size / 512.0f));
        }
        return true;
    }

    if (primitive == "text") {
        float x, y, fontSize;
        if (tokens.size() < 6 ||
            !parseFloatToken(tokens[1], x) || !parseFloatToken(tokens[2], y) ||
            !parseFloatToken(tokens[3], fontSize))
            return false;

        const auto color = pluginColor(tokens, 4);
        if (color.next >= tokens.size())
            return false;

        std::string text = tokens[color.next];
        for (std::size_t i = color.next + 1; i < tokens.size(); ++i) {
            text += ' ';
            text += tokens[i];
        }

        const float scaledFontSize = std::max(8.0f, fontSize * size / 512.0f);
        const ImVec2 center = pluginIconPoint(origin, size, x, y);
        const ImVec2 textSize = ImGui::GetFont()->CalcTextSizeA(
            scaledFontSize, FLT_MAX, 0.0f, text.c_str());
        const ImVec2 textPos(center.x - textSize.x * .5f,
                             center.y - textSize.y * .5f);
        draw->AddText(ImGui::GetFont(), scaledFontSize, textPos, color.value, text.c_str());
        return true;
    }

    return false;
}

void drawPluginIcon(const PluginMetadata & metadata,
                    const ImVec2 & origin,
                    float size,
                    bool viewPlugin)
{
    const auto icon = metadataSection(metadata, "icon");
    if (icon.empty()) {
        drawDefaultPluginIcon(origin, size, viewPlugin);
        return;
    }

    bool drewPrimitive = false;
    for (const auto & raw : icon)
        drewPrimitive = drawPluginIconPrimitive(raw, origin, size) || drewPrimitive;

    // Invalid explicit icon data should never turn into a large visual error
    // marker in the browser. Keep the generic glyph only as a quiet fallback.
    if (!drewPrimitive)
        drawDefaultPluginIcon(origin, size, viewPlugin);
}

bool pluginFilterMatches(
    const std::string & name,
    const PluginMetadata & metadata,
    const char * filter)
{
    if (!filter || !*filter)
        return true;

    auto lower = [](std::string value) {
        std::transform(value.begin(), value.end(), value.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return value;
    };

    const auto query = lower(filter);
    return lower(name).find(query) != std::string::npos ||
           lower(firstMetadata(metadata, "description")).find(query) != std::string::npos;
}

void drawPluginGroup(const char * label, const std::set<std::string> & plugins)
{
    if (plugins.empty() || !ImGui::BeginMenu(label))
        return;

    for (const auto & plugin : plugins)
        ImGui::MenuItem(plugin.c_str());

    ImGui::EndMenu();
}

std::string pluginPersistence(const PluginMetadata & metadata)
{
    const auto value = firstMetadata(metadata, "persistence", "main");
    if (value == "view" || value == "silent")
        return value;
    return "main";
}

std::string pluginPersistence(const std::string & plugin)
{
    const auto * metadata = core::helper::PluginRepository::getPluginMetadata(plugin);
    return metadata ? pluginPersistence(*metadata) : "main";
}

bool isBrowsablePlugin(const PluginMetadata & metadata)
{
    // Silent implementation helpers and autoload bridges are runtime details.
    // Main/model plugins and view plugins are both explicit user-facing choices.
    return pluginPersistence(metadata) != "silent" &&
           metadataSection(metadata, "auto-load").empty();
}

struct PluginBrowserEntry {
    std::string name;
    PluginMetadata metadata;
    bool loaded = false;
};

} // namespace

class PluginMenu : public BaseMenuBar {
public:
    void draw() override
    {
        if (!ImGui::BeginMenu("Plugins"))
            return;

        if (ImGui::MenuItem("Browse plugins...")) {
            core::helper::PluginRepository::refreshMetadata();
            if (!m_open)
                m_filter.fill('\0');
            m_open = true;
            m_status.clear();
        }

        ImGui::Separator();

        std::set<std::string> loaded;
        core::helper::PluginRepository::getLoadedPlugins(loaded);

        std::set<std::string> modelPlugins;
        std::set<std::string> viewPlugins;
        std::set<std::string> silentPlugins;
        for (const auto & plugin : loaded) {
            const auto persistence = pluginPersistence(plugin);
            if (persistence == "view")
                viewPlugins.insert(plugin);
            else if (persistence == "silent")
                silentPlugins.insert(plugin);
            else
                modelPlugins.insert(plugin);
        }

        drawPluginGroup("plugins", modelPlugins);
        drawPluginGroup("viewer", viewPlugins);
        drawPluginGroup("silent", silentPlugins);

        std::set<std::string> autoload;
        core::helper::PluginRepository::getAutoLoadedPlugins(autoload);
        drawPluginGroup("autoload", autoload);

        std::set<std::string> internal;
        core::helper::PluginRepository::getInternalLibs(internal);
        drawPluginGroup("internal", internal);

        std::set<std::string> system;
        core::helper::PluginRepository::getSystemLibs(system);
        drawPluginGroup("system", system);

        ImGui::EndMenu();
    }

    void update() override
    {
        if (!m_open)
            return;

        if (!ImGui::Begin("Assist Plugins", &m_open, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::End();
            return;
        }

        const auto manifests = core::helper::PluginRepository::getPluginMetadata();
        std::vector<PluginBrowserEntry> entries;
        entries.reserve(manifests.size());

        for (const auto & [name, metadata] : manifests) {
            if (!isBrowsablePlugin(metadata) ||
                !pluginFilterMatches(name, metadata, m_filter.data()))
                continue;

            entries.push_back({
                name,
                metadata,
                core::helper::PluginRepository::getHandle(name) != nullptr
            });
        }

        std::sort(entries.begin(), entries.end(), [](const auto & a, const auto & b) {
            if (a.loaded != b.loaded)
                return a.loaded > b.loaded;
            return a.name < b.name;
        });

        std::string pluginToLoad;
        bool refreshAfterFrame = false;

        ImGui::SetNextItemWidth(360.0f);
        ImGui::InputTextWithHint(
            "##plugin-filter", "Filter plugins...", m_filter.data(), m_filter.size());
        ImGui::SameLine();
        if (ImGui::Button("Refresh"))
            refreshAfterFrame = true;

        ImGui::BeginChild("plugin-list", ImVec2(540, 450), true);
        if (entries.empty())
            ImGui::TextDisabled("No browsable plugin manifests found");

        for (const auto & entry : entries) {
            const auto & name = entry.name;
            const auto & metadata = entry.metadata;
            const bool isLoaded = entry.loaded;
            const bool isViewPlugin = pluginPersistence(metadata) == "view";

            ImGui::PushID(name.c_str());
            const auto pos = ImGui::GetCursorScreenPos();
            ImGui::Dummy(ImVec2(42, 42));
            ImGui::SameLine();
            ImGui::BeginGroup();

            if (isLoaded)
                ImGui::PushStyleColor(
                    ImGuiCol_Text, ImVec4(0.25f, 0.85f, 0.35f, 1.0f));

            const bool selected = ImGui::Selectable(
                name.c_str(), false, ImGuiSelectableFlags_AllowDoubleClick,
                ImVec2(470, 20));

            if (isLoaded)
                ImGui::PopStyleColor();

            if (selected && !isLoaded &&
                ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                pluginToLoad = name;

            const auto description =
                firstMetadata(metadata, "description", "No description");
            ImGui::TextDisabled("%s", description.c_str());

            ImGui::EndGroup();

            // Draw custom icon primitives after the row widgets. Selectable and
            // other ImGui items therefore cannot paint over the plugin icon.
            drawPluginIcon(metadata, pos, 38.0f, isViewPlugin);

            ImGui::Spacing();
            ImGui::PopID();
        }
        ImGui::EndChild();

        if (!m_status.empty()) {
            const ImVec4 color = m_statusError
                ? ImVec4(0.9f, 0.3f, 0.3f, 1.0f)
                : ImVec4(0.25f, 0.85f, 0.35f, 1.0f);
            ImGui::TextColored(color, "%s", m_status.c_str());
        }

        ImGui::End();

        if (refreshAfterFrame)
            core::helper::PluginRepository::refreshMetadata();

        if (!pluginToLoad.empty()) {
            const bool ok = PluginGuiCatalog::loadPlugin(pluginToLoad);
            m_statusError = !ok;
            m_status = ok
                ? "Loaded " + pluginToLoad
                : "Failed to load " + pluginToLoad;
        }
    }

private:
    bool m_open = false;
    bool m_statusError = false;
    std::array<char, 128> m_filter{};
    std::string m_status;
};

void MenuBar::draw_ordered_menus(MainWindow* window) {
    auto& menu = getMenu();
    const auto file = menu.childMenu("File");
    // Keep the built-in entries first regardless of plugin registration order.
    // Snapshot the registry so a menu action may register another menu safely.
    const auto entries = menu.m_childs;
    file->draw();
    for (const auto& entry : entries)
        if (std::dynamic_pointer_cast<PluginMenu>(entry)) entry->draw();
    draw_view_menu(window);
    for (const auto& entry : entries)
        if (entry != file && !std::dynamic_pointer_cast<PluginMenu>(entry)) entry->draw();
}

static void initPlugin(void);
static void initPlugin(void) {

    auto & main_menu = MenuBar::getMenu();
    main_menu.childMenu("File");
    // assist_imgui itself owns the Plugins entry so it remains available even
    // when the application starts with no optional Assist plugin loaded.
    main_menu.addItem(BaseMenuBar::SPtr(new PluginMenu()));

}

// Run at shared-library load on MSVC, Apple Clang and GCC alike.
static const bool mainMenuAutoregistered = []() {
    initPlugin();
    return true;
}();

}
