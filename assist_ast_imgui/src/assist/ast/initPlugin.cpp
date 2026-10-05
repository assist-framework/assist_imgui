#include <assist/ast/AstFactory.h>
#include <assist/ast/AstPluginState.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/visual/custom_gui/PluginGuiCatalog.h>
#include <assist/ast/AstSaveStatus.h>

namespace assist::xml::imgui {

    class ImguiClickParamUtilsImgui : public visual::ImguiClickParamUtils {
    public:
        ImVec4 getColor(core::BaseData * d) override {
            if (!d) return ImVec4(0.5f,0.5f,0.5f,1.f);
            switch (ast::AstSaveStatus::effectiveDecision(d)) {
            case ast::AstSaveStatus::Decision::EXCLUDE: return ImVec4(0.85f,0.2f,0.2f,1.f);
            case ast::AstSaveStatus::Decision::LOADED: return ImVec4(1.f,0.55f,0.1f,1.f);
            case ast::AstSaveStatus::Decision::OMIT: return ImVec4(0.5f,0.5f,0.5f,1.f);
            case ast::AstSaveStatus::Decision::CURRENT:
                if (auto * status = d->internalData().get_or_create<ast::AstSaveStatus>();
                    status && status->getMode() == ast::AstSaveStatus::MODE_FORCE_SAVE)
                    return ImVec4(0.2f,0.78f,0.32f,1.f);
                return ImVec4(0.25f,0.5f,1.f,1.f);
            }
            return ImVec4(0.5f,0.5f,0.5f,1.f);
        }

        void change_mode(core::BaseData * d) override {
            if (auto s = d->internalData().get_or_create<ast::AstSaveStatus>()) s->change_mode();
        }
    };

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        core::RootContext::getRootContext()->internalData().get_or_create<visual::ImguiClickParamUtils, ImguiClickParamUtilsImgui>();

        // The generic ImGui layer can load a plugin directly in a bare app.
        // Once AST support is present, replace that fallback with the AST-aware
        // loader so manifest autoload and persistence rules are honored.
        visual::PluginGuiCatalog::setPluginLoader([](std::string plugin) {
            return ast::AstPluginState::loadPlugin(std::move(plugin));
        });
    }

}
