# hypractive

Hypractive centers a dot on the top-right corner of the focused window's outer border.

## Install

```sh
hyprpm update
hyprpm add https://github.com/sh224/hypractive
hyprpm enable hypractive
```

## Configure

Add to `hyprland.lua` (Hyprland 0.57.2). Defaults shown; keep only the options you change.

```lua
hl.on("hyprland.start", function() hl.exec_cmd("hyprpm reload") end)

if hl.get_config("plugin.hypractive.enabled") ~= nil then
    hl.config({
        plugin = {
            hypractive = {
                enabled = true,
                dot_size = 10,
                dot_color = "#0000aaff", -- RGBA; follows window opacity
                dot_offset_x = 0,        -- positive: right
                dot_offset_y = 0,        -- positive: up
                dot_rounding = -1,       -- negative: window rounding; 0: square
                decorate_under = false,  -- true: behind the window
                decorate_floating = true,
                decorate_grouped = true,
            },
        },
    })
end
```

Size, offsets and rounding use logical pixels (−32768 to 32767); sizes below 1 become 1.

**Upgrading from 0.55.0/0.56.0:** `decorate_grouped` is no longer inverted; flip your old value to keep the same behavior.
