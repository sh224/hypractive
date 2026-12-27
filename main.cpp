#define WLR_USE_UNSTABLE

#include <unistd.h>

#include <any>
#include <hyprland/src/Compositor.hpp>
#include <hyprland/src/desktop/view/window/Window.hpp>
#include <hyprland/src/config/ConfigManager.hpp>
#include <hyprland/src/config/shared/parserUtils/ParserUtils.hpp>
#include <hyprland/src/render/Renderer.hpp>
#include <hyprland/src/event/EventBus.hpp>

#include "dotDeco.hpp"
#include "globals.hpp"

// Do NOT change this function.
APICALL EXPORT std::string PLUGIN_API_VERSION() {
    return HYPRLAND_API_VERSION;
}

static void onNewWindow(PHLWINDOW window) {
    HyprlandAPI::addWindowDecoration(PHANDLE, window, makeShared<CHyprdot>(window));
}

APICALL EXPORT PLUGIN_DESCRIPTION_INFO PLUGIN_INIT(HANDLE handle) {
    PHANDLE = handle;

    const std::string HASH        = __hyprland_api_get_hash();
    const std::string CLIENT_HASH = __hyprland_api_get_client_hash();

    if (HASH != CLIENT_HASH) {
        HyprlandAPI::addNotification(PHANDLE, "[hypractive] Failure in initialization: Version mismatch (headers ver is not equal to running hyprland ver)",
                                     CHyprColor{1.0, 0.2, 0.2, 1.0}, 5000);
        throw std::runtime_error("[hypractive] Version mismatch");
    }

    vars.enabled          = makeShared<Config::Values::CBoolValue>("plugin:hypractive:enabled", "Whether to show active window indicator", true);
    vars.dotSize          = makeShared<Config::Values::CIntValue>("plugin:hypractive:dot_size", "Size of the window indicator", 10);
    vars.dotOffsetX       = makeShared<Config::Values::CIntValue>("plugin:hypractive:dot_offset_x", "X offset for the window indicator", 0);
    vars.dotOffsetY       = makeShared<Config::Values::CIntValue>("plugin:hypractive:dot_offset_y", "Y offset for the window indicator", 0);
    vars.dotColor         = makeShared<Config::Values::CColorValue>("plugin:hypractive:dot_color", "Color of the indicator", 0xff0000aa);
    vars.dotRounding      = makeShared<Config::Values::CIntValue>("plugin:hypractive:dot_rounding", "Rounding for the indicator", -1);
    vars.decorateUnder    = makeShared<Config::Values::CBoolValue>("plugin:hypractive:decorate_under", "Whether to draw decoration under or over window", false);
    vars.decorateFloating = makeShared<Config::Values::CBoolValue>("plugin:hypractive:decorate_floating", "Wether to decorate floating windows", true);
    vars.decorateGrouped  = makeShared<Config::Values::CBoolValue>("plugin:hypractive:decorate_grouped", "Wether to decorate grouped windows", true);

    HyprlandAPI::addConfigValueV2(PHANDLE, vars.enabled);
    HyprlandAPI::addConfigValueV2(PHANDLE, vars.dotSize);
    HyprlandAPI::addConfigValueV2(PHANDLE, vars.dotOffsetX);
    HyprlandAPI::addConfigValueV2(PHANDLE, vars.dotOffsetY);
    HyprlandAPI::addConfigValueV2(PHANDLE, vars.dotColor);
    HyprlandAPI::addConfigValueV2(PHANDLE, vars.dotRounding);
    HyprlandAPI::addConfigValueV2(PHANDLE, vars.decorateUnder);
    HyprlandAPI::addConfigValueV2(PHANDLE, vars.decorateFloating);
    HyprlandAPI::addConfigValueV2(PHANDLE, vars.decorateGrouped);

    HyprlandAPI::reloadConfig();

    static auto P = Event::bus()->m_events.window.open.listen([&](PHLWINDOW w) { onNewWindow(w); });

    // add deco to existing windows
    for (auto& w : Desktop::windowState()->windows()) {
        if (w->isHidden() || !w->mapped())
            continue;

        HyprlandAPI::addWindowDecoration(PHANDLE, w, makeShared<CHyprdot>(w));
    }

    return {"hypractive", "A plugin to add a minimally intrusive active window indicator.", "sh", "1.0"};
}

APICALL EXPORT void PLUGIN_EXIT() {
    g_pHyprRenderer->context().m_pass.removeAllOfType("CDotPassElement");
}
