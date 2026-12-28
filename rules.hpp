#pragma once

#include <cstdint>
#include <optional>
#include <string_view>
#include <hyprland/src/desktop/DesktopTypes.hpp>
#include <hyprland/src/layout/LayoutManager.hpp>
#include "globals.hpp"

std::optional<Layout::eRectCorner> parseCorner(std::string_view raw);

// Snapshot the current global settings before applying window rules.
struct SIndicatorSettings {
    bool                enabled  = vars.enabled->value();
    Layout::eRectCorner corner   = parseCorner(vars.corner->value()).value_or(Layout::CORNER_TOPRIGHT);
    int64_t             size     = vars.size->value();
    int64_t             insetX   = vars.insetX->value();
    int64_t             insetY   = vars.insetY->value();
    int64_t             color    = vars.color->value();
    int64_t             rounding = vars.rounding->value();
    bool                under    = vars.decorateUnder->value();

    bool                operator==(const SIndicatorSettings&) const = default;
};

void               registerEffects();
void               unregisterEffects();
SIndicatorSettings settingsFor(const PHLWINDOW& window);
