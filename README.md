# hypractive

Hypractive centers a dot on the top-right corner of the focused window's outer border.

## Install

```sh
hyprpm update
hyprpm add https://github.com/sh224/hypractive
hyprpm enable hypractive
```

## Configure

Add to `hyprland.lua` (Hyprland 0.57.2). Global defaults and two optional rules are shown.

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
            },
        },
    })

    hl.window_rule({
        match = { group = true },
        ["hypractive:enabled"] = false,
    })
    hl.window_rule({
        match = { workspace = "3" },
        ["hypractive:dot_size"] = 14,
        ["hypractive:dot_color"] = "#ff8800ff",
    })
end
```

Size, offsets and rounding use logical pixels (−32768 to 32767); sizes below 1 become 1.

Use `hypractive:<option>` for any of the seven options in `hl.window_rule`.
The last matching rule wins per option, even over global `enabled = false`.
Invalid values log a warning on match and fall back to the global setting.
Hyprland's `decorate = false` always wins. Launch rules in `hl.exec_cmd` are unsupported.

**Upgrading:** Remove `decorate_grouped` and `decorate_floating`. To hide the dot,
use the group rule above or change its match to `{ float = true }`.
