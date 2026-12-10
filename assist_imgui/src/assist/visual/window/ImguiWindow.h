
#pragma once

#include <assist/visual/window/VideoRecorder.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <functional>
#include <iomanip>
#include <memory>
#include <numeric>
#include <set>
#include <sstream>
#include <vector>

#include <assist/core/model/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/vector.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <imfilebrowser.h>
#include <assist/visual/window/MainWindow.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/widget/WidgetData.h>

namespace assist::visual {

//ImFontAtlas * getGlobalFont();

class BaseImguiWindow : public visual::MainWindow {
public:

    BaseImguiWindow()
    : m_imguicontext(NULL) {}

    ~BaseImguiWindow() override {
        if (VideoRecorder::instance() && VideoRecorder::instance()->records(this))
            VideoRecorder::instance()->stop();
        if (m_imguicontext)
            ImGui::DestroyContext(m_imguicontext);
    }

    void createContext() override {
        m_imguicontext = ImGui::CreateContext();
        ImGui::SetCurrentContext(m_imguicontext);
        ImGui::GetIO().IniFilename = NULL;
        setContext();
    }

    void setContext() override {
        ImGui::SetCurrentContext(m_imguicontext);
    }

    bool init() override {
        const char* glsl_version = "#version 130";
        if (! ImGui_ImplOpenGL3_Init(glsl_version)) {
            std::cerr << "cannot ImGui_ImplOpenGL3_Init" << std::endl;
            return false;
        }

        ImGuiIO& io = ImGui::GetIO();
        io.MouseDrawCursor = false;

        return true;
    }

    void draw_begin() override {
        ImGui_ImplOpenGL3_NewFrame();

        ImGui::NewFrame();

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(m_imguicontext->IO.DisplaySize);
        ImGui::Begin("Content", nullptr,
            ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoSavedSettings |
            ImGuiWindowFlags_NoBringToFrontOnFocus);
    }

    void draw_content() override {
        visual::MenuBar::draw_menu(this);
        draw_window();
        showPopup();
    }

    void draw_end() override {
        ImGui::End();
        ImGui::EndFrame(); // <-- Added
        ImGui::Render();
        auto* draw = ImGui::GetDrawData();
        const ImVec2 density = draw->FramebufferScale;
        const auto native = nativeFramebufferScale();
        if (native.first > 0.0f && native.second > 0.0f)
            draw->FramebufferScale = ImVec2(native.first, native.second);
        ImGui_ImplOpenGL3_RenderDrawData(draw);
        draw->FramebufferScale = density;
        // The native backend can now replay this frame's draw data into an
        // export framebuffer, without evaluating widgets a second time.
    }

    virtual void draw_window() = 0;

    void addPopupWidget(std::function<bool()> w,const std::string & name) override {
        auto it = m_popup_widget.find(name);
        if (it!=m_popup_widget.cend()) return;
        m_popup_widget[name] = w;
    }

//    ImFontAtlas * getFont() { return &m_font_atlas; }

protected:
    ImGuiContext* m_imguicontext;
    std::map<std::string,std::function<bool()>> m_popup_widget;
//    ImFontAtlas m_font_atlas;

    void showPopup() {
        std::vector<std::string> toErase;

        for (auto it=m_popup_widget.cbegin();it!=m_popup_widget.cend();it++) {
            ImGui::PushID(&it->first);
            bool open = true;

            ImGui::SetNextWindowSize(ImVec2(400, 300), ImGuiCond_Appearing); // ou ImGuiCond_Once

            if (ImGui::Begin(it->first.c_str(), &open)) {
                if (!it->second()) //only if false becase if the function return true open can still be false if user wants to close the window
                    open = false;
            }
            ImGui::End();
            ImGui::PopID();

            if (!open) toErase.push_back(it->first);
        }

        for (auto it=toErase.cbegin();it!=toErase.cend();it++)
            m_popup_widget.erase(*it);
    }
};

class ImguiWindow : public BaseImguiWindow {
    friend class BaseCustomGUI;
public:

    void selectTab(const std::string& name) override { m_selectedTab = name; }
    std::string viewTabStyle() const override { return m_viewTabStyle; }
    void setViewTabStyle(const std::string& style) override {
        if (style != "auto" && style != "tabs" && style != "compact") return;
        m_viewTabStyle = style;
        m_splitTabSelections.assign(m_splitPaneViews.size(), "##Uninitialized");
        if (!m_splitViewsVertically) m_selectedTab = m_currentTab;
    }
    bool supportsViewSplit() const override { return true; }
    bool viewSplitEnabled() const override { return m_splitViewsVertically; }
    void setViewSplitEnabled(bool enabled) override {
        if (enabled && !m_splitViewsVertically) m_splitTabSelections.clear();
        if (!enabled && m_splitViewsVertically && m_activeSplitPane < m_splitPaneViews.size())
            m_selectedTab = m_splitPaneViews[m_activeSplitPane];
        m_splitViewsVertically = enabled;
        if (enabled) ensureSplitPanes();
    }
    void toggleViewSplit() override {
        setViewSplitEnabled(!m_splitViewsVertically);
    }
    std::string viewSplitLayout() const override {
        std::ostringstream stream;
        stream << std::setprecision(9);
        for (std::size_t i = 0; i < m_splitWeights.size(); ++i) {
            if (i) stream << ',';
            stream << m_splitWeights[i];
        }
        return stream.str();
    }
    void setViewSplitLayout(const std::string& layout) override {
        std::vector<float> weights;
        std::istringstream stream(layout);
        std::string entry;
        while (std::getline(stream, entry, ',')) {
            try {
                const float value = std::stof(entry);
                if (std::isfinite(value) && value > 0.0f)
                    weights.push_back(value);
            } catch (...) {
                weights.clear();
                break;
            }
        }
        m_splitWeights = std::move(weights);
        normalizeSplitWeights();
    }
    std::string viewSplitPanes() const override {
        std::ostringstream stream;
        for (std::size_t i = 0; i < m_splitPaneViews.size(); ++i) {
            if (i) stream << ',';
            stream << (m_splitPaneViews[i].empty()
                ? std::string("-") : encodePaneName(m_splitPaneViews[i]));
        }
        return stream.str();
    }
    void setViewSplitPanes(const std::string& layout) override {
        m_splitTabSelections.clear();
        m_splitPaneLayoutExplicit = !layout.empty();
        if (layout.empty()) {
            m_splitPaneViews.clear();
            ensureSplitPanes();
            return;
        }
        std::vector<std::string> panes;
        std::istringstream stream(layout);
        std::string entry;
        while (std::getline(stream, entry, ','))
            panes.push_back(entry == "-" ? std::string() : decodePaneName(entry));
        if (!panes.empty())
            m_splitPaneViews = std::move(panes);
        ensureSplitPanes();
    }

    void draw_window() override {
        std::vector<BaseCustomGUI*> gui;
        auto custom_gui = core::RootContext::getRootContext()->internalData().get_or_create<CustomGuiContainer>();
        for (auto it=custom_gui->getCustomGui().cbegin();it!=custom_gui->getCustomGui().cend();it++) {
            auto cgui = (*it);
            if (cgui->getWindowId() == getId()) gui.push_back(cgui.get());
        }

        if (m_splitViewsVertically) {
            drawSplitView(custom_gui);
        } else if (gui.size()==0) {
            custom_gui->draw_default_gui(this);
        } else if (!showViewTabs(custom_gui)) {
            auto selected = std::find_if(gui.begin(), gui.end(), [&](auto* view) {
                return view->getName() == (m_selectedTab.empty() ? m_currentTab : m_selectedTab);
            });
            auto* view = selected != gui.end() ? *selected : gui.front();
            const auto views = custom_gui->getCustomGui();
            std::string choice;
            bool close = false, detach = false;
            const bool changed = drawViewSelector(view, views, choice, close, detach, false, false);
            if (changed) {
                for (const auto& entry : views)
                    if (entry->getName() == choice && entry->getWindowId() == getId())
                        view = entry.get();
            }
            m_currentTab = view->getName();
            // Restore this selection if the next frame switches back to tabs.
            m_selectedTab = m_currentTab;
            if (close) view->setWindowId(0);
            else if (detach) detachView(view);
            else view->draw_from_window(this);
        } else if (!gui.empty()) {
            if (!ImGui::BeginTabBar("MainTabBar",ImGuiTabBarFlags_Reorderable)) return;

            std::set<BaseCustomGUI*> toClose;
            BaseCustomGUI* doubleClickGui = NULL;

            for (auto it = gui.cbegin(); it != gui.cend(); ++it) {
                BaseCustomGUI* custom_gui = *it;

                bool open = true;
                const bool select = m_selectedTab == custom_gui->getName();
                if (ImGui::BeginTabItem((custom_gui->getName()).c_str(), &open,
                        select ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None)) {
                    m_currentTab = custom_gui->getName();

                    if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                        doubleClickGui = custom_gui;
                    }

                    custom_gui->draw_from_window(this);
                    ImGui::EndTabItem();
                }

                if (!open)
                    toClose.insert((*it));
            }

            m_selectedTab.clear();
            std::string choice;
            bool close = false, detach = false;
            BaseCustomGUI* selected = nullptr;
            for (auto* view : gui)
                if (view->getName() == m_currentTab) selected = view;
            if (drawViewSelector(selected, custom_gui->getCustomGui(), choice, close, detach, false, true))
                m_selectedTab = choice;
            if (close && selected) toClose.insert(selected);
            if (detach && selected) doubleClickGui = selected;
            ImGui::EndTabBar();

            for (auto it=toClose.cbegin();it!=toClose.cend();it++) {
                (*it)->setWindowId(0);
            }

            if (doubleClickGui) {
                detachView(doubleClickGui);
            }

        }
    }

private:
    std::string m_selectedTab;
    std::string m_currentTab;
    std::string m_viewTabStyle = "auto";
    bool m_splitViewsVertically = false;
    bool m_splitPaneLayoutExplicit = false;
    std::vector<float> m_splitWeights;
    std::vector<std::string> m_splitPaneViews;
    std::vector<std::string> m_splitTabSelections;
    std::size_t m_activeSplitPane = 0;

    bool showViewTabs(CustomGuiContainer* container) const {
        if (m_viewTabStyle != "auto") return m_viewTabStyle == "tabs";
        return std::count_if(container->getCustomGui().begin(), container->getCustomGui().end(),
            [&](const auto& view) {
                return view->getWindowId() == m_id && view->getClassName() != "CustomGuiContext";
            }) > 2;
    }

    // Both presentations expose the same actions. The compact header is only
    // a quiet view title; its menu keeps switching and closing discoverable.
    bool drawViewSelector(BaseCustomGUI* current,
                          const std::vector<BaseCustomGUI::SPtr>& views,
                          std::string& choice, bool& close, bool& detach,
                          bool allowPicker, bool tabButton) {
        bool clicked;
        if (tabButton) {
            clicked = ImGui::TabItemButton("...###ViewOptions", ImGuiTabItemFlags_Trailing);
        } else {
            const std::string label = (current ? current->getName() : "New view") + "  v###ViewOptions";
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0, .5f));
            clicked = ImGui::Button(label.c_str(), ImVec2(std::min(260.0f,
                ImGui::GetContentRegionAvail().x), ImGui::GetTextLineHeight() + 4.0f));
            ImGui::PopStyleVar();
            ImGui::PopStyleColor(2);
        }
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Switch, close or detach a view");
        if (clicked) ImGui::OpenPopup("##ViewOptionsMenu");
        bool changed = false;
        if (ImGui::BeginPopup("##ViewOptionsMenu")) {
            for (const auto& entry : views) {
                auto* view = entry.get();
                if (view->getWindowId() != getId()) continue;
                ImGui::PushID(view);
                if (ImGui::MenuItem(view->getName().c_str(), nullptr, view == current)) {
                    choice = view->getName();
                    changed = true;
                }
                ImGui::PopID();
            }
            if (allowPicker && ImGui::MenuItem("New view...")) {
                choice.clear();
                changed = true;
            }
            ImGui::Separator();
            close = ImGui::MenuItem("Close view", nullptr, false, current != nullptr);
            detach = ImGui::MenuItem("Detach view", nullptr, false, current != nullptr);
            ImGui::EndPopup();
        }
        return changed;
    }

    static std::string encodePaneName(const std::string& value) {
        static constexpr char digits[] = "0123456789ABCDEF";
        std::string encoded;
        encoded.reserve(value.size() * 2);
        for (const unsigned char character : value) {
            encoded.push_back(digits[character >> 4]);
            encoded.push_back(digits[character & 0x0f]);
        }
        return encoded;
    }

    static std::string decodePaneName(const std::string& value) {
        auto digit = [](char character) -> int {
            if (character >= '0' && character <= '9') return character - '0';
            if (character >= 'A' && character <= 'F') return character - 'A' + 10;
            if (character >= 'a' && character <= 'f') return character - 'a' + 10;
            return -1;
        };
        if (value.size() % 2) return {};
        std::string decoded;
        decoded.reserve(value.size() / 2);
        for (std::size_t i = 0; i < value.size(); i += 2) {
            const int high = digit(value[i]);
            const int low = digit(value[i + 1]);
            if (high < 0 || low < 0) return {};
            decoded.push_back(static_cast<char>((high << 4) | low));
        }
        return decoded;
    }

    void normalizeSplitWeights() {
        float total = 0.0f;
        for (float& weight : m_splitWeights) {
            if (!std::isfinite(weight) || weight <= 0.0f)
                weight = 0.0f;
            total += weight;
        }
        if (total <= 0.0f) {
            m_splitWeights.clear();
            return;
        }
        for (float& weight : m_splitWeights)
            weight /= total;
    }

    void ensureSplitWeights(std::size_t count) {
        if (m_splitWeights.size() == count) {
            normalizeSplitWeights();
            if (!m_splitWeights.empty()) return;
        }
        m_splitWeights.assign(count, count ? 1.0f / static_cast<float>(count) : 0.0f);
    }

    void ensureSplitPanes() {
        constexpr std::size_t defaultPaneCount = 2;
        if (m_splitPaneViews.empty())
            m_splitPaneViews.resize(defaultPaneCount);
        if (m_splitPaneViews.size() < defaultPaneCount)
            m_splitPaneViews.resize(defaultPaneCount);
        ensureSplitWeights(m_splitPaneViews.size());
    }

    BaseCustomGUI* findPaneGui(CustomGuiContainer* container, std::size_t pane) {
        if (pane >= m_splitPaneViews.size() || m_splitPaneViews[pane].empty())
            return nullptr;
        for (const auto& entry : container->getCustomGui()) {
            auto* gui = entry.get();
            if (!gui || gui->getName() != m_splitPaneViews[pane])
                continue;
            auto* owner = gui->getWindowId() ? getBackend()->getWindow(gui->getWindowId()) : nullptr;
            if (owner && owner != this) {
                m_splitPaneViews[pane].clear();
                return nullptr;
            }
            gui->setWindowId(getId());
            return gui;
        }
        m_splitPaneViews[pane].clear();
        return nullptr;
    }

    void drawGuiPicker(CustomGuiContainer* container, std::size_t pane) {
        if (auto* selected = container->draw_available_gui(this))
            m_splitPaneViews[pane] = selected->getName();
    }

    void adoptAttachedGuis(CustomGuiContainer* container) {
        if (m_splitPaneLayoutExplicit)
            return;

        std::vector<BaseCustomGUI*> attached;
        for (const auto& entry : container->getCustomGui()) {
            auto* gui = entry.get();
            if (!gui || gui->getClassName() == "CustomGuiContext" ||
                gui->getWindowId() != getId())
                continue;
            attached.push_back(gui);
        }
        if (attached.empty())
            return;

        for (auto* gui : attached) {
            if (std::find(m_splitPaneViews.begin(), m_splitPaneViews.end(),
                          gui->getName()) != m_splitPaneViews.end())
                continue;
            const auto empty = std::find(
                m_splitPaneViews.begin(), m_splitPaneViews.end(), std::string());
            if (empty == m_splitPaneViews.end())
                break;
            *empty = gui->getName();
        }
    }

    void drawSplitPane(CustomGuiContainer* container, std::size_t pane,
                       float width, float height,
                       const std::vector<BaseCustomGUI::SPtr>& views,
                       std::vector<std::pair<std::size_t, std::string>>& selections,
                       std::set<BaseCustomGUI*>& toClose,
                       std::set<BaseCustomGUI*>& toDetach) {
        ImGui::PushID(static_cast<int>(pane));
        if (ImGui::BeginChild("##SplitPane", ImVec2(width, height), true,
                              ImGuiWindowFlags_NoSavedSettings)) {
            auto* gui = findPaneGui(container, pane);
            if (ImGui::IsWindowFocused(ImGuiFocusedFlags_ChildWindows))
                m_activeSplitPane = pane;
            const auto selectedName = m_splitPaneViews[pane];
            const bool restoreSelection = m_splitTabSelections[pane] != selectedName;
            const bool tabs = showViewTabs(container);
            if (tabs && ImGui::BeginTabBar("##PaneTabs", ImGuiTabBarFlags_Reorderable
                    | ImGuiTabBarFlags_TabListPopupButton
                    | ImGuiTabBarFlags_FittingPolicyScroll)) {
                for (const auto& entry : views) {
                    auto* view = entry.get();
                    if (view->getWindowId() != getId()) continue;
                    bool open = true;
                    // Keep the tab identity stable when Main context renames a view.
                    const std::string label = view->getName() + "###View"
                        + std::to_string(reinterpret_cast<std::uintptr_t>(view));
                    const auto flags = restoreSelection && selectedName == view->getName()
                        ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None;
                    if (ImGui::BeginTabItem(label.c_str(), &open, flags)) {
                        if (!restoreSelection && selectedName != view->getName())
                            selections.emplace_back(pane, view->getName());
                        if (ImGui::IsItemHovered()
                            && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                            toDetach.insert(view);
                        ImGui::EndTabItem();
                    }
                    if (!open) toClose.insert(view);
                }
                if (ImGui::BeginTabItem("New view###Picker", nullptr,
                        (restoreSelection && selectedName.empty()
                            ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None)
                        | ImGuiTabItemFlags_Trailing)) {
                    if (!restoreSelection && !selectedName.empty())
                        selections.emplace_back(pane, std::string());
                    ImGui::EndTabItem();
                }
                std::string choice;
                bool close = false, detach = false;
                if (drawViewSelector(gui, views, choice, close, detach, true, true))
                    selections.emplace_back(pane, choice);
                if (close && gui) toClose.insert(gui);
                if (detach && gui) toDetach.insert(gui);
                ImGui::EndTabBar();
                m_splitTabSelections[pane] = selectedName;
            } else if (!tabs) {
                m_splitTabSelections[pane] = "##Uninitialized";
                std::string choice;
                bool close = false, detach = false;
                if (drawViewSelector(gui, views, choice, close, detach, true, false))
                    selections.emplace_back(pane, choice);
                if (close && gui) toClose.insert(gui);
                if (detach && gui) toDetach.insert(gui);
            }
            if (!gui) {
                drawGuiPicker(container, pane);
            } else if (!toClose.count(gui) && !toDetach.count(gui)) {
                gui->draw_from_window(this);
                // Track renames performed by the view or Main context.
                m_splitPaneViews[pane] = gui->getName();
            }
        }
        ImGui::EndChild();
        ImGui::PopID();
    }

    void drawSplitView(CustomGuiContainer* container) {
        ensureSplitPanes();
        adoptAttachedGuis(container);
        // A newly created/restored tab bar must select this pane's saved view,
        // including the empty catalogue, instead of ImGui's first-tab default.
        m_splitTabSelections.resize(m_splitPaneViews.size(), "##Uninitialized");
        const auto views = container->getCustomGui();
        std::vector<std::pair<std::size_t, std::string>> selections;
        std::set<BaseCustomGUI*> toClose, toDetach;
        if (!m_selectedTab.empty()) {
            selections.emplace_back(std::min(m_activeSplitPane, m_splitPaneViews.size() - 1),
                                    m_selectedTab);
            m_selectedTab.clear();
        }
        const ImVec2 available = ImGui::GetContentRegionAvail();
        constexpr float splitterWidth = 7.0f;
        constexpr float minimumPaneWidth = 90.0f;
        const float totalPaneWidth = std::max(
            1.0f, available.x
                - splitterWidth * static_cast<float>(m_splitPaneViews.size() - 1));
        std::vector<float> widths(m_splitPaneViews.size());
        for (std::size_t i = 0; i < widths.size(); ++i)
            widths[i] = totalPaneWidth * m_splitWeights[i];

        for (std::size_t i = 0; i < widths.size(); ++i) {
            drawSplitPane(container, i, widths[i], available.y,
                          views, selections, toClose, toDetach);
            if (i + 1 == widths.size())
                continue;

            ImGui::SameLine(0.0f, 0.0f);
            ImGui::PushID(static_cast<int>(i));
            ImGui::InvisibleButton("##SplitSeparator",
                                   ImVec2(splitterWidth, available.y));
            const ImVec2 separatorMin = ImGui::GetItemRectMin();
            const ImVec2 separatorMax = ImGui::GetItemRectMax();
            const ImU32 separatorColor = ImGui::IsItemActive()
                ? ImGui::GetColorU32(ImGuiCol_SeparatorActive)
                : ImGui::IsItemHovered()
                    ? ImGui::GetColorU32(ImGuiCol_SeparatorHovered)
                    : ImGui::GetColorU32(ImGuiCol_Separator);
            ImGui::GetWindowDrawList()->AddLine(
                ImVec2((separatorMin.x + separatorMax.x) * 0.5f, separatorMin.y),
                ImVec2((separatorMin.x + separatorMax.x) * 0.5f, separatorMax.y),
                separatorColor, ImGui::IsItemActive() ? 3.0f : 1.0f);

            if (ImGui::IsItemActive() && totalPaneWidth > 1.0f) {
                const float minWidth = std::min(
                    minimumPaneWidth, (widths[i] + widths[i + 1]) * 0.45f);
                const float delta = std::clamp(
                    ImGui::GetIO().MouseDelta.x,
                    minWidth - widths[i], widths[i + 1] - minWidth);
                m_splitWeights[i] += delta / totalPaneWidth;
                m_splitWeights[i + 1] -= delta / totalPaneWidth;
                normalizeSplitWeights();
            }
            ImGui::PopID();
            ImGui::SameLine(0.0f, 0.0f);
        }
        // Apply changes after all panes have drawn: a stateful GUI must never
        // render twice in the same frame when a tab moves between panes.
        for (const auto& [pane, name] : selections) {
            auto other = name.empty() ? m_splitPaneViews.end()
                : std::find(m_splitPaneViews.begin(), m_splitPaneViews.end(), name);
            if (other != m_splitPaneViews.end())
                std::swap(*other, m_splitPaneViews[pane]);
            else
                m_splitPaneViews[pane] = name;
            m_activeSplitPane = pane;
            m_splitPaneLayoutExplicit = true;
        }
        for (const auto& entry : views) {
            auto* view = entry.get();
            if (!toClose.count(view) && !toDetach.count(view)) continue;
            for (auto& name : m_splitPaneViews)
                if (name == view->getName()) name.clear();
            view->setWindowId(0);
            if (toDetach.count(view) && !toClose.count(view)) detachView(view);
        }
    }

    static void detachView(BaseCustomGUI* custom_gui) {
        assist::core::helper::Scheduler::executeLater([custom_gui] {
            static std::atomic_size_t nextWindowId{0};
            const std::string name = "external_window_" +
                std::to_string(nextWindowId.fetch_add(1, std::memory_order_relaxed));
            auto* window = assist::visual::MainWindow::create<assist::visual::ImguiWindow>(
                name.c_str(), 25);
            if (window == nullptr) {
                std::cerr << "Cannot create external glfw window" << std::endl;
                return;
            }
            custom_gui->setWindowId(window->getId());
        });
    }



};

}
