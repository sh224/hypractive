#pragma once

#include <hyprland/src/config/values/types/BoolValue.hpp>
#include <hyprland/src/config/values/types/ColorValue.hpp>
#include <hyprland/src/config/values/types/IntValue.hpp>
#include <hyprland/src/config/values/types/StringValue.hpp>
#include <hyprland/src/helpers/memory/Memory.hpp>

struct SVars {
    SP<Config::Values::CBoolValue>   enabled;
    SP<Config::Values::CStringValue> corner;
    SP<Config::Values::CIntValue>    size;
    SP<Config::Values::CIntValue>    insetX;
    SP<Config::Values::CIntValue>    insetY;
    SP<Config::Values::CColorValue>  color;
    SP<Config::Values::CIntValue>    rounding;
    SP<Config::Values::CBoolValue>   decorateUnder;
};

inline SVars vars = {};
