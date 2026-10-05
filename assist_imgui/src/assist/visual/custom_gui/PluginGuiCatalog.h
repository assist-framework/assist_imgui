#pragma once

#include <functional>
#include <string>
#include <vector>

namespace assist::visual {

class BaseCustomGUI;
class CustomGuiContainer;

struct PluginGuiEntry {
    std::string plugin;
    std::string className;
    std::string label;
    std::string description;
};

// ImGui owns the semantics of the generic [gui] manifest section. Core only
// exposes strings. Each line uses: ClassName|Human readable label.
class PluginGuiCatalog {
public:
    using Loader = std::function<bool(std::string)>;

    static bool parseDeclaration(const std::string & declaration,
                                 std::string & className,
                                 std::string & label);

    // Returns owned strings so callers remain safe if loading a plugin refreshes
    // PluginRepository's manifest map while the UI is processing the entry.
    static std::vector<PluginGuiEntry> entries();

    static void setPluginLoader(Loader loader);

    // Load a plugin through the AST-aware loader when available. In a bare
    // ImGui application, fall back to PluginRepository so manifest-advertised
    // GUIs can still bootstrap their own plugin.
    static bool loadPlugin(const std::string & plugin);

    static BaseCustomGUI * create(const PluginGuiEntry & entry,
                                  CustomGuiContainer * container,
                                  std::size_t windowId);
};

} // namespace assist::visual
