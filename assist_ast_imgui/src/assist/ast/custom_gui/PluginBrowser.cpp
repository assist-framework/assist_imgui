#include <assist/ast/custom_gui/PluginBrowser.h>

#include <assist/ast/AstPluginState.h>

namespace assist::ast::imgui {

bool PluginBrowserMenu::loadPlugin(std::string plugin)
{
    // AstPluginState::loadPlugin() can refresh the manifest registry while it
    // resolves dependencies. Own the plugin name across that refresh so callers
    // never retain a reference into PluginRepository's metadata map.
    return AstPluginState::loadPlugin(std::move(plugin));
}

void PluginBrowserMenu::draw()
{
    // Plugin presentation belongs to assist_imgui. Keeping this AST-side menu
    // intentionally empty avoids registering a second Plugins/Browse Plugins UI
    // while preserving the AST-aware loader bridge for existing integrations.
}

void PluginBrowserMenu::update()
{
}

} // namespace assist::ast::imgui
