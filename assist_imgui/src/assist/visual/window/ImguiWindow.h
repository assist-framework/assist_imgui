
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
#include <assist/visual/window/ViewSplitLayout.h>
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
    std::size_t viewPaneCount() const override {
        return m_splitViewsVertically ? std::max(std::size_t(2), m_splitLayout.count()) : 1;
    }
    std::string viewPaneName(std::size_t pane) const override {
        if (m_splitViewsVertically)
            return pane < m_splitPaneViews.size() ? m_splitPaneViews[pane] : std::string();
        if (pane != 0) return {};
        auto* container = core::RootContext::getRootContext()->internalData().get_or_create<CustomGuiContainer>();
        const std::string selected = m_selectedTab.empty() ? m_currentTab : m_selectedTab;
        std::string first;
        for (const auto& view : container->getCustomGui()) {
            if (view->getWindowId() != m_id) continue;
            if (view->getName() == selected) return selected;
            if (first.empty()) first = view->getName();
        }
        return first;
    }
    void selectViewPane(std::size_t pane, const std::string& name) override {
        if (pane >= viewPaneCount()) return;
        auto* container = core::RootContext::getRootContext()->internalData().get_or_create<CustomGuiContainer>();
        if (name.empty()) {
            if (m_splitViewsVertically) {
                ensureSplitPanes();
                m_splitPaneViews[pane].clear();
                m_activeSplitPane = pane;
                m_splitPaneLayoutExplicit = true;
                m_selectedTab.clear();
            } else {
                auto* context = container->createCustomGUI("CustomGuiContext");
                context->setWindowId(getId());
                selectTab(context->getName());
            }
            return;
        }
        const auto& views = container->getCustomGui();
        if (std::none_of(views.begin(), views.end(), [&](const auto& view) {
                return view->getWindowId() == getId() && view->getName() == name;
            })) return;
        if (!m_splitViewsVertically) { selectTab(name); return; }
        ensureSplitPanes();
        adoptAttachedGuis(container);
        auto other = std::find(m_splitPaneViews.begin(), m_splitPaneViews.end(), name);
        if (other != m_splitPaneViews.end()) std::swap(*other, m_splitPaneViews[pane]);
        else m_splitPaneViews[pane] = name;
        m_selectedTab.clear();
        m_activeSplitPane = pane;
        m_splitPaneLayoutExplicit = true;
    }
    std::size_t activeViewPane() const override {
        return m_splitViewsVertically ? m_activeSplitPane : 0;
    }
    void splitViewPane(std::size_t pane, bool sideBySide) override {
        if (pane >= viewPaneCount() || viewPaneCount() >= 128) return;
        if (!m_splitViewsVertically) {
            const auto selected = viewPaneName(0);
            m_splitLayout.reset();
            m_splitPaneViews = {selected};
        }
        if (!m_splitLayout.split(pane, sideBySide)) return;
        m_splitPaneViews.insert(m_splitPaneViews.begin() + pane + 1, std::string());
        // An unassigned pane displays MainContext until a GUI is created there.
        m_splitViewsVertically = true;
        m_splitPaneLayoutExplicit = true;
        m_selectedTab.clear();
        m_activeSplitPane = pane + 1;
    }
    void removeViewPane(std::size_t pane) override {
        if (!m_splitViewsVertically || !m_splitLayout.remove(pane)) return;
        m_splitPaneViews.erase(m_splitPaneViews.begin() + pane);
        if (m_activeSplitPane > pane) --m_activeSplitPane;
        m_activeSplitPane = std::min(m_activeSplitPane, m_splitPaneViews.size() - 1);
        m_splitPaneLayoutExplicit = true;
        if (m_splitPaneViews.size() == 1) setViewSplitEnabled(false);
    }
    void previewViewSplit(std::size_t pane, bool sideBySide) override {
        if (pane >= viewPaneCount()) return;
        m_previewPane = static_cast<int>(pane);
        m_previewSideBySide = sideBySide;
    }
    bool supportsViewSplit() const override { return true; }
    bool viewSplitEnabled() const override { return m_splitViewsVertically; }
    void setViewSplitEnabled(bool enabled) override {
        if (!enabled && m_splitViewsVertically && m_activeSplitPane < m_splitPaneViews.size())
            m_selectedTab = m_splitPaneViews[m_activeSplitPane];
        m_splitViewsVertically = enabled;
        if (enabled) {
            ensureSplitPanes();
            auto* container = core::RootContext::getRootContext()->internalData().get_or_create<CustomGuiContainer>();
            adoptAttachedGuis(container);
        }
    }
    void toggleViewSplit() override {
        setViewSplitEnabled(!m_splitViewsVertically);
    }
    std::string viewSplitLayout() const override {
        return m_splitLayout.serialize();
    }
    void setViewSplitLayout(const std::string& layout) override {
        if (!m_splitLayout.restore(layout)) m_splitLayout.reset();
        ensureSplitPanes();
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
        m_splitPaneLayoutExplicit = !layout.empty();
        if (layout.empty()) {
            m_splitPaneViews.clear();
            ensureSplitPanes();
            return;
        }
        std::vector<std::string> panes;
        std::set<std::string> usedNames;
        std::istringstream stream(layout);
        std::string entry;
        while (panes.size() < 128 && std::getline(stream, entry, ',')) {
            auto name = entry == "-" ? std::string() : decodePaneName(entry);
            if (!name.empty() && !usedNames.insert(name).second) name.clear();
            panes.push_back(std::move(name));
        }
        if (!panes.empty())
            m_splitPaneViews = std::move(panes);
        // Older files may specify the panes without their column weights.
        while (m_splitLayout.count() < m_splitPaneViews.size())
            m_splitLayout.split(m_splitLayout.count() - 1, true);
        ensureSplitPanes();
    }

    void draw_window() override {
        const ImVec2 contentStart = ImGui::GetCursorScreenPos();
        const ImVec2 contentSize = ImGui::GetContentRegionAvail();
        m_paneRects.assign(viewPaneCount(), {contentStart, contentStart + contentSize});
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
        } else if (gui.size() == 1) {
            m_currentTab = gui.front()->getName();
            m_selectedTab.clear();
            gui.front()->draw_from_window(this);
        } else if (!gui.empty()) {
            if (!ImGui::BeginTabBar("MainTabBar",ImGuiTabBarFlags_Reorderable)) {
                for (auto* view : gui) view->setDisplayed(false);
                return;
            }

            std::set<BaseCustomGUI*> toClose;
            BaseCustomGUI* doubleClickGui = NULL;

            for (auto it = gui.cbegin(); it != gui.cend(); ++it) {
                BaseCustomGUI* custom_gui = *it;

                bool open = true;
                const bool select = m_selectedTab == custom_gui->getName();
                ImGui::BeginDisabled(!custom_gui->isAvailable());
                const bool tab_open=ImGui::BeginTabItem((custom_gui->getName()).c_str(), &open,
                        select ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None);
                ImGui::EndDisabled();
                if (tab_open) {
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
            ImGui::EndTabBar();

            for (auto it=toClose.cbegin();it!=toClose.cend();it++) {
                (*it)->setDisplayed(false);
                (*it)->setWindowId(0);
            }

            if (doubleClickGui) {
                detachView(doubleClickGui);
            }

        }
        for (auto* view : gui)
            if (view->lastDrawFrame() != ImGui::GetFrameCount()) view->setDisplayed(false);
        if (!m_splitViewsVertically) rememberView(m_currentTab);
        drawPaneOverlay();
    }

private:
    std::string m_selectedTab;
    std::string m_currentTab;
    bool m_splitViewsVertically = false;
    bool m_splitPaneLayoutExplicit = false;
    ViewSplitLayout m_splitLayout;
    std::vector<std::string> m_splitPaneViews;
    std::size_t m_activeSplitPane = 0;
    std::vector<std::string> m_recentViews;
    struct PaneRect { ImVec2 min, max; };
    std::vector<PaneRect> m_paneRects;
    int m_previewPane = -1;
    bool m_previewSideBySide = true;

    void rememberView(const std::string& name) {
        if (name.empty()) return;
        m_recentViews.erase(std::remove(m_recentViews.begin(), m_recentViews.end(), name), m_recentViews.end());
        m_recentViews.push_back(name);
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

    void ensureSplitPanes() {
        if (m_splitViewsVertically && m_splitLayout.count() == 1)
            m_splitLayout.split(0, true);
        m_splitPaneViews.resize(m_splitLayout.count());
        m_activeSplitPane = std::min(m_activeSplitPane, m_splitPaneViews.size() - 1);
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
                       float width, float height) {
        ImGui::PushID(static_cast<int>(pane));
        const auto start = ImGui::GetCursorScreenPos();
        m_paneRects[pane] = {start, start + ImVec2(width, height)};
        if (ImGui::BeginChild("##SplitPane", ImVec2(width, height), true,
                              ImGuiWindowFlags_NoSavedSettings)) {
            auto* gui = findPaneGui(container, pane);
            if (ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows) && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
                m_activeSplitPane = pane;
            if (!gui) {
                container->draw_default_gui(this);
            } else {
                gui->draw_from_window(this);
                m_splitPaneViews[pane] = gui->getName();
            }
            // Route selection requested during drawing to its originating pane.
            if (!m_selectedTab.empty()) {
                const auto selected = m_selectedTab;
                m_selectedTab.clear();
                selectViewPane(pane, selected);
            }
            if (pane == m_activeSplitPane) rememberView(m_splitPaneViews[pane]);
        }
        ImGui::EndChild();
        ImGui::PopID();
    }

    void drawSplitView(CustomGuiContainer* container) {
        ensureSplitPanes();
        adoptAttachedGuis(container);
        if (!m_selectedTab.empty()) {
            const std::string selected = m_selectedTab;
            m_selectedTab.clear();
            selectViewPane(std::min(m_activeSplitPane, m_splitPaneViews.size() - 1), selected);
        }
        std::size_t pane = 0;
        drawSplitNode(container, m_splitLayout.root, ImGui::GetCursorScreenPos(),
                      ImGui::GetContentRegionAvail(), pane);
    }

    void drawSplitNode(CustomGuiContainer* container, ViewSplitLayout::Node& node,
                       ImVec2 position, ImVec2 size, std::size_t& pane) {
        size.x = std::max(1.0f, size.x);
        size.y = std::max(1.0f, size.y);
        ImGui::SetCursorScreenPos(position);
        if (node.leaf()) {
            drawSplitPane(container, pane++, size.x, size.y);
            return;
        }
        const bool horizontal = node.sideBySide;
        const float extent = horizontal ? size.x : size.y;
        const float separator = std::min(7.0f, extent * 0.1f);
        const float available = std::max(1.0f, extent - separator);
        const float minimum = std::min(90.0f, available * 0.4f);
        float first = std::clamp(available * node.ratio, minimum, available - minimum);
        const auto offset = [horizontal](float distance) {
            return horizontal ? ImVec2(distance, 0) : ImVec2(0, distance);
        };
        ImGui::SetCursorScreenPos(position + offset(first));
        ImGui::PushID(&node);
        ImGui::InvisibleButton("##SplitSeparator", horizontal ? ImVec2(separator, size.y) : ImVec2(size.x, separator));
        const bool dragging = ImGui::IsItemActive();
        const bool hovered = ImGui::IsItemHovered();
        if (hovered || dragging)
            ImGui::SetMouseCursor(horizontal ? ImGuiMouseCursor_ResizeEW : ImGuiMouseCursor_ResizeNS);
        if (dragging) {
            const float delta = horizontal ? ImGui::GetIO().MouseDelta.x : ImGui::GetIO().MouseDelta.y;
            first = std::clamp(first + delta, minimum, available - minimum);
            node.ratio = first / available;
        }
        const ImU32 color = ImGui::GetColorU32(dragging ? ImGuiCol_SeparatorActive :
                                              hovered ? ImGuiCol_SeparatorHovered : ImGuiCol_Separator);
        const ImVec2 middle = position + offset(first + separator * 0.5f);
        ImGui::GetWindowDrawList()->AddLine(middle,
            middle + (horizontal ? ImVec2(0, size.y) : ImVec2(size.x, 0)), color, dragging ? 3.0f : 1.0f);
        ImGui::PopID();
        drawSplitNode(container, *node.first, position,
                      horizontal ? ImVec2(first, size.y) : ImVec2(size.x, first), pane);
        drawSplitNode(container, *node.second, position + offset(first + separator),
                      horizontal ? ImVec2(available - first, size.y) : ImVec2(size.x, available - first), pane);
    }

    void drawPaneOverlay() {
        auto* draw = ImGui::GetForegroundDrawList();
        if (m_splitViewsVertically && m_activeSplitPane < m_paneRects.size()) {
            const auto& rect = m_paneRects[m_activeSplitPane];
            draw->AddRect(rect.min, rect.max, ImGui::GetColorU32(ImGuiCol_HeaderActive), 0, 0, 1.5f);
        }
        if (m_previewPane >= 0 && static_cast<std::size_t>(m_previewPane) < m_paneRects.size()) {
            const auto& rect = m_paneRects[m_previewPane];
            const ImVec2 middle = (rect.min + rect.max) * 0.5f;
            const ImVec2 start = m_previewSideBySide ? ImVec2(middle.x, rect.min.y) : ImVec2(rect.min.x, middle.y);
            draw->AddLine(start, m_previewSideBySide ? ImVec2(middle.x, rect.max.y) : ImVec2(rect.max.x, middle.y),
                          IM_COL32(65, 185, 240, 240), 3.0f);
        }
        m_previewPane = -1;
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
