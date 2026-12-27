#pragma once

#include <cstdint>
#include <hyprland/src/desktop/DesktopTypes.hpp>

struct SDotSettings {
    bool    enabled;
    int64_t size, offsetX, offsetY, color, rounding;
    bool    under;

    bool    operator==(const SDotSettings&) const = default;
};

void         registerEffects();
void         unregisterEffects();
SDotSettings settingsFor(const PHLWINDOW& window);
