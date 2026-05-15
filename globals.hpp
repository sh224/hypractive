#pragma once

#include <hyprland/src/config/values/types/BoolValue.hpp>
#include <hyprland/src/config/values/types/ColorValue.hpp>
#include <hyprland/src/config/values/types/IntValue.hpp>
#include <hyprland/src/plugins/PluginAPI.hpp>

inline HANDLE PHANDLE = nullptr;

struct SVars {
    SP<Config::Values::CBoolValue>  enabled;
    SP<Config::Values::CIntValue>   dotSize;
    SP<Config::Values::CIntValue>   dotOffsetX;
    SP<Config::Values::CIntValue>   dotOffsetY;
    SP<Config::Values::CColorValue> dotColor;
    SP<Config::Values::CIntValue>   dotRounding;
    SP<Config::Values::CBoolValue>  decorateUnder;
    SP<Config::Values::CBoolValue>  decorateFloating;
    SP<Config::Values::CBoolValue>  decorateGrouped;
};

inline SVars vars = {};
