#pragma once

#include <cstdint>
#include <hyprland/src/desktop/DesktopTypes.hpp>
#include "globals.hpp"

// Snapshot the current global settings before applying window rules.
struct SIndicatorSettings {
    bool    enabled  = vars.enabled->value();
    int64_t size     = vars.size->value();
    int64_t offsetX  = vars.offsetX->value();
    int64_t offsetY  = vars.offsetY->value();
    int64_t color    = vars.color->value();
    int64_t rounding = vars.rounding->value();
    bool    under    = vars.decorateUnder->value();

    bool    operator==(const SIndicatorSettings&) const = default;
};

void               registerEffects();
void               unregisterEffects();
SIndicatorSettings settingsFor(const PHLWINDOW& window);
