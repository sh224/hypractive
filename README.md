# hypractive

Hypractive centers a dot on the top-right corner of the focused window's
outer border.

## Install with `hyprpm`

```sh
hyprpm update
hyprpm add https://github.com/sh224/hypractive
hyprpm enable hypractive
```

## Configure Hyprland 0.57.2

These are the plugin defaults. In `hyprland.lua`, keep just the options you
want to change. The guard lets Hyprland read the file before the plugin loads.

```lua
if hl.get_config("plugin.hypractive.enabled") ~= nil then
    hl.config({
        plugin = {
            hypractive = {
                enabled = true,
                dot_size = 10,
                dot_color = "#0000aaff", -- RGBA; alpha also follows window opacity
                dot_offset_x = 0,        -- positive moves right
                dot_offset_y = 0,        -- positive moves up
                dot_rounding = -1,       -- negative inherits window rounding; 0 is square
                decorate_under = false,  -- true draws behind the window
                decorate_floating = true,
                decorate_grouped = true,
            },
        },
    })
end
```

Size, offsets and rounding use logical pixels (−32768 to 32767). Sizes below
one count as one. The corner radius is capped at half the dot size, rounded
to the nearest physical pixel. Dots up to two physical pixels stay square.

**Upgrading from the 0.55.0 or 0.56.0 pin:** Those builds applied
`decorate_grouped` backwards. `true` now shows the dot on grouped windows.
Invert your old value to keep the same appearance.

If you don't already load enabled plugins at startup, add this once:

```lua
hl.on("hyprland.start", function() hl.exec_cmd("hyprpm reload") end)
```

## Contributing

Feel free to open issues and MRs with fixes.
