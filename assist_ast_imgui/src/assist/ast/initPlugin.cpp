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
                if (auto * status = ast::AstSaveStatus::forData(d);
                    status && (status->getMode() == ast::AstSaveStatus::MODE_FORCE_SAVE || status->wasUserEdited()))
                    return ImVec4(0.2f,0.78f,0.32f,1.f);
                return ImVec4(0.25f,0.5f,1.f,1.f);
            }
            return ImVec4(0.5f,0.5f,0.5f,1.f);
        }

        const char * getStatusText(core::BaseData * d) override {
            if (!d) return "Save status unavailable";

            switch (ast::AstSaveStatus::effectiveDecision(d)) {
            case ast::AstSaveStatus::Decision::EXCLUDE:
                return "Will not be saved";
            case ast::AstSaveStatus::Decision::LOADED:
                return "Will preserve the loaded value";
            case ast::AstSaveStatus::Decision::OMIT:
                return "Will be omitted (default value)";
            case ast::AstSaveStatus::Decision::CURRENT:
                if (auto * status = ast::AstSaveStatus::forData(d);
                    status && (status->getMode() == ast::AstSaveStatus::MODE_FORCE_SAVE || status->wasUserEdited()))
                    return "Will save the current value (forced)";
                return "Will save the current value";
            }
            return "Save status unavailable";
        }

        const char * getStatusTooltip(core::BaseData * d) override {
            if (!d) return "Save status unavailable.";

            switch (ast::AstSaveStatus::effectiveDecision(d)) {
            case ast::AstSaveStatus::Decision::EXCLUDE:
                return "Red — Excluded by default or forced no-save; click to override.";
            case ast::AstSaveStatus::Decision::LOADED:
                return "Orange — Loaded value: saving keeps the original value loaded from the AST file.";
            case ast::AstSaveStatus::Decision::OMIT:
                return "Gray — Default value: this data is unchanged/default and will be omitted from the AST file.";
            case ast::AstSaveStatus::Decision::CURRENT:
                if (auto * status = ast::AstSaveStatus::forData(d);
                    status && (status->getMode() == ast::AstSaveStatus::MODE_FORCE_SAVE || status->wasUserEdited()))
                    return "Green — Forced save: the current value will be written to the AST file even if it would normally be omitted.";
                return "Blue — Modified native Data: current value will be saved.";
            }
            return "Save status unavailable.";
        }

        void change_mode(core::BaseData * d) override {
            if (!d) return;
            // Manual persistence selection replaces the automatic edit mark.
            if (auto* status = ast::AstSaveStatus::forData(d))
                status->change_mode();
        }
    };

    class AstUserDataEditNotifier final : public visual::UserDataEditNotifier {
    public:
        void dataEdited(core::BaseData* data) override {
            ast::AstSaveStatus::markUserEdited(data);
        }
    };

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        auto& internal = core::RootContext::getRootContext()->internalData();
        internal.get_or_create<visual::ImguiClickParamUtils, ImguiClickParamUtilsImgui>();
        internal.get_or_create<visual::UserDataEditNotifier, AstUserDataEditNotifier>();

        // The generic ImGui layer can load a plugin directly in a bare app.
        // Once AST support is present, replace that fallback with the AST-aware
        // loader so manifest autoload and persistence rules are honored.
        visual::PluginGuiCatalog::setPluginLoader([](std::string plugin) {
            return ast::AstPluginState::loadPlugin(std::move(plugin));
        });
    }

}
