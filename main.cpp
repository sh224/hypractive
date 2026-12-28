#include <cstdint>
#include <expected>
#include <stdexcept>
#include <string>
#include <string_view>

#include <hyprland/src/desktop/state/WindowState.hpp>
#include <hyprland/src/desktop/view/window/Window.hpp>
#include <hyprland/src/desktop/view/window/WindowPresentation.hpp>
#include <hyprland/src/event/EventBus.hpp>
#include <hyprland/src/plugins/PluginAPI.hpp>
#include <hyprland/src/render/Renderer.hpp>

#include "indicator.hpp"
#include "globals.hpp"
#include "rules.hpp"

// Do NOT change this function.
APICALL EXPORT std::string PLUGIN_API_VERSION() {
    return HYPRLAND_API_VERSION;
}

static void registerSettings(HANDLE handle) {
    using namespace Config::Values;
    constexpr auto REFRESH = Config::Supplementary::REFRESH_WINDOW_STATES;
    const auto     add     = [handle](auto value) {
        if (!HyprlandAPI::addConfigValueV2(handle, value))
            throw std::runtime_error(std::string{"[hypractive] Failed to register "} + value->name());
        return value;
    };
    const auto addBool = [&](const char* name, const char* description, bool def) {
        return add(makeShared<CBoolValue>(name, description, def, SBoolValueOptions{.refresh = REFRESH}));
    };
    const auto addPixels = [&](const char* name, const char* description, Config::INTEGER def) {
        return add(makeShared<CIntValue>(name, description, def, SIntValueOptions{.min = INT16_MIN, .max = INT16_MAX, .refresh = REFRESH}));
    };
    const auto addColor = [&](const char* name, const char* description, Config::INTEGER def) {
        return add(makeShared<CColorValue>(name, description, def, SColorValueOptions{.refresh = REFRESH}));
    };
    const auto validateCorner = [](const Config::STRING& value) -> std::expected<void, std::string> {
        if (!parseCorner(value))
            return std::unexpected("Expected top_left, top_right, bottom_left or bottom_right");
        return {};
    };

    vars.enabled = addBool("plugin:hypractive:enabled", "Whether to show active window indicator", true);
    vars.corner =
        add(makeShared<CStringValue>("plugin:hypractive:corner", "Window corner to highlight", "top_right", SStringValueOptions{.validator = validateCorner, .refresh = REFRESH}));
    vars.size          = addPixels("plugin:hypractive:size", "Indicator size in logical pixels (minimum 1)", 10);
    vars.insetX        = addPixels("plugin:hypractive:inset_x", "Horizontal inset (positive moves inward)", 0);
    vars.insetY        = addPixels("plugin:hypractive:inset_y", "Vertical inset (positive moves inward)", 0);
    vars.color         = addColor("plugin:hypractive:color", "Color of the indicator", 0xffffffff);
    vars.rounding      = addPixels("plugin:hypractive:rounding", "Indicator corner radius (negative values inherit window rounding)", -1);
    vars.decorateUnder = addBool("plugin:hypractive:decorate_under", "Whether to draw decoration under or over window", false);
}

APICALL EXPORT PLUGIN_DESCRIPTION_INFO PLUGIN_INIT(HANDLE handle) {
    if (std::string_view{__hyprland_api_get_hash()} != __hyprland_api_get_client_hash()) {
        HyprlandAPI::addNotification(handle, "[hypractive] Failure in initialization: Version mismatch (headers ver is not equal to running hyprland ver)",
                                     CHyprColor{1.0, 0.2, 0.2, 1.0}, 5000);
        throw std::runtime_error("[hypractive] Version mismatch");
    }

    registerSettings(handle);
    registerEffects();

    const auto updateRules = [](const PHLWINDOW& window) {
        for (const auto& decoration : window->presentation().decorations()) {
            if (auto* indicator = dynamic_cast<CIndicator*>(decoration.get())) {
                indicator->updateRules(window);
                return true;
            }
        }
        return false;
    };
    const auto decorate = [handle, updateRules](const PHLWINDOW& window) {
        // A remapped window can emit window.open again with its decorations intact.
        if (!updateRules(window))
            HyprlandAPI::addWindowDecoration(handle, window, makeShared<CIndicator>(window));
    };
    static auto listener = Event::bus()->m_events.window.open.listen(decorate);
    static auto rules    = Event::bus()->m_events.window.updateRules.listen(updateRules);
    // Cross-workspace swaps can move a window without a rule update.
    static auto moved = Event::bus()->m_events.window.moveToWorkspace.listen([updateRules](PHLWINDOW window, PHLWORKSPACE) { updateRules(window); });

    for (const auto& window : Desktop::windowState()->windows()) {
        if (window->mapped())
            decorate(window);
    }

    return {"hypractive", "A plugin to add a minimally intrusive active window indicator.", "sh", "4.0"};
}

APICALL EXPORT void PLUGIN_EXIT() {
    unregisterEffects();
    g_pHyprRenderer->context().m_pass.removeAllOfType(CIndicator::PASS_NAME);
}
