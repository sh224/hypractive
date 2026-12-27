#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

#include <hyprland/src/desktop/state/WindowState.hpp>
#include <hyprland/src/desktop/view/window/Window.hpp>
#include <hyprland/src/desktop/view/window/WindowPresentation.hpp>
#include <hyprland/src/event/EventBus.hpp>
#include <hyprland/src/plugins/PluginAPI.hpp>
#include <hyprland/src/render/Renderer.hpp>

#include "dotDeco.hpp"
#include "globals.hpp"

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

    vars.enabled          = addBool("plugin:hypractive:enabled", "Whether to show active window indicator", true);
    vars.dotSize          = addPixels("plugin:hypractive:dot_size", "Indicator size in logical pixels (minimum 1)", 10);
    vars.dotOffsetX       = addPixels("plugin:hypractive:dot_offset_x", "Horizontal offset (positive moves right)", 0);
    vars.dotOffsetY       = addPixels("plugin:hypractive:dot_offset_y", "Vertical offset (positive moves up)", 0);
    vars.dotColor         = addColor("plugin:hypractive:dot_color", "Color of the indicator", 0xff0000aa);
    vars.dotRounding      = addPixels("plugin:hypractive:dot_rounding", "Indicator corner radius (negative values inherit window rounding)", -1);
    vars.decorateUnder    = addBool("plugin:hypractive:decorate_under", "Whether to draw decoration under or over window", false);
    vars.decorateFloating = addBool("plugin:hypractive:decorate_floating", "Whether to decorate floating windows", true);
    vars.decorateGrouped  = addBool("plugin:hypractive:decorate_grouped", "Whether to decorate grouped windows", true);
}

APICALL EXPORT PLUGIN_DESCRIPTION_INFO PLUGIN_INIT(HANDLE handle) {
    if (std::string_view{__hyprland_api_get_hash()} != __hyprland_api_get_client_hash()) {
        HyprlandAPI::addNotification(handle, "[hypractive] Failure in initialization: Version mismatch (headers ver is not equal to running hyprland ver)",
                                     CHyprColor{1.0, 0.2, 0.2, 1.0}, 5000);
        throw std::runtime_error("[hypractive] Version mismatch");
    }

    registerSettings(handle);

    const auto decorate = [handle](const PHLWINDOW& window) {
        // A remapped window can emit window.open again with its decorations intact.
        for (const auto& decoration : window->presentation().decorations()) {
            if (dynamic_cast<CHyprdot*>(decoration.get()))
                return;
        }
        HyprlandAPI::addWindowDecoration(handle, window, makeShared<CHyprdot>(window));
    };
    static auto listener = Event::bus()->m_events.window.open.listen(decorate);

    for (const auto& window : Desktop::windowState()->windows()) {
        if (window->mapped())
            decorate(window);
    }

    return {"hypractive", "A plugin to add a minimally intrusive active window indicator.", "sh", "1.0"};
}

APICALL EXPORT void PLUGIN_EXIT() {
    g_pHyprRenderer->context().m_pass.removeAllOfType(CHyprdot::PASS_NAME);
}
