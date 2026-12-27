#pragma once

#include <cstdint>
#include <hyprland/src/desktop/DesktopTypes.hpp>
#include "globals.hpp"

// Snapshot the current global settings before applying window rules.
struct SDotSettings {
    bool    enabled  = vars.enabled->value();
    int64_t size     = vars.dotSize->value();
    int64_t offsetX  = vars.dotOffsetX->value();
    int64_t offsetY  = vars.dotOffsetY->value();
    int64_t color    = vars.dotColor->value();
    int64_t rounding = vars.dotRounding->value();
    bool    under    = vars.decorateUnder->value();

    bool    operator==(const SDotSettings&) const = default;
};

void         registerEffects();
void         unregisterEffects();
SDotSettings settingsFor(const PHLWINDOW& window);
