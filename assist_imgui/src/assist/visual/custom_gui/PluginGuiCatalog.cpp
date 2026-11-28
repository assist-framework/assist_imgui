#include <assist/visual/custom_gui/PluginGuiCatalog.h>

#include <assist/core/helper/PluginRepository.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

#include <algorithm>
#include <cctype>

namespace assist::visual {
namespace {

PluginGuiCatalog::Loader & loader()
{
    static PluginGuiCatalog::Loader value;
    return value;
}

std::string trim(std::string value)
{
    auto first = std::find_if_not(value.begin(), value.end(),
        [](unsigned char c) { return std::isspace(c); });
    auto last = std::find_if_not(value.rbegin(), value.rend(),
        [](unsigned char c) { return std::isspace(c); }).base();
    if (first >= last)
        return {};
    return std::string(first, last);
}

std::string firstMetadataLine(const core::helper::PluginMetadata & metadata,
                              const std::string & section,
                              const std::string & fallback = {})
{
    const auto it = metadata.find(section);
    return (it == metadata.end() || it->second.empty()) ? fallback : it->second.front();
}

} // namespace

bool PluginGuiCatalog::parseDeclaration(const std::string & declaration,
                                        std::string & className,
                                        std::string & label)
{
    const auto separator = declaration.find('|');
    className = trim(declaration.substr(0, separator));
    if (className.empty()) {
        label.clear();
        return false;
    }

    label = separator == std::string::npos
        ? className
        : trim(declaration.substr(separator + 1));
    if (label.empty())
        label = className;
    return true;
}

std::vector<PluginGuiEntry> PluginGuiCatalog::entries()
{
    std::vector<PluginGuiEntry> result;

    // Build value-owned catalogue entries from the manifest cache. Callers may
    // subsequently load a plugin, which refreshes/swaps PluginRepository's
    // metadata map; no PluginGuiEntry must retain references into that cache.
    const auto & manifests = core::helper::PluginRepository::getPluginMetadata();

    for (const auto & [plugin, metadata] : manifests) {
        // ForkDashboard is a runtime-only tool. Older installed manifests may
        // still advertise it, but it must not appear before its plugin loads.
        if (plugin == "assist_fork_imgui" &&
            core::helper::PluginRepository::getHandle(plugin) == nullptr)
            continue;
        const auto gui = metadata.find("gui");
        if (gui == metadata.end())
            continue;

        const auto pluginDescription = firstMetadataLine(metadata, "description", plugin);
        for (const auto & declaration : gui->second) {
            PluginGuiEntry entry;
            entry.plugin = plugin;
            if (!parseDeclaration(declaration, entry.className, entry.label))
                continue;

            const auto registered = CustomGUIFactory::getEntries().find(entry.className);
            entry.description = registered == CustomGUIFactory::getEntries().end()
                ? pluginDescription
                : registered->second.getDescription();
            result.push_back(std::move(entry));
        }
    }

    std::sort(result.begin(), result.end(), [](const auto & a, const auto & b) {
        if (a.label != b.label)
            return a.label < b.label;
        return a.plugin < b.plugin;
    });
    return result;
}

void PluginGuiCatalog::setPluginLoader(Loader value)
{
    loader() = std::move(value);
}

bool PluginGuiCatalog::loadPlugin(const std::string & plugin)
{
    if (plugin.empty())
        return false;

    if (loader())
        return loader()(plugin);

    core::helper::PluginRepository::load_plugin(plugin);
    return core::helper::PluginRepository::getHandle(plugin) != nullptr;
}

BaseCustomGUI * PluginGuiCatalog::create(const PluginGuiEntry & entry,
                                         CustomGuiContainer * container,
                                         std::size_t windowId)
{
    if (!container || entry.className.empty())
        return nullptr;

    auto hasClass = [&entry]() {
        return CustomGUIFactory::getEntries().find(entry.className) !=
               CustomGUIFactory::getEntries().end();
    };

    // Loading an unloaded provider may refresh plugin metadata and register
    // the advertised GUI factory. `entry` owns its strings, so this remains
    // safe even when the manifest cache is replaced during loadPlugin().
    if (!hasClass() && !loadPlugin(entry.plugin))
        return nullptr;

    if (!hasClass())
        return nullptr;

    auto * gui = container->createCustomGUI(entry.className);
    if (gui)
        gui->setWindowId(windowId);
    return gui;
}

} // namespace assist::visual
