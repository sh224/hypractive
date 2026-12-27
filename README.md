# hypractive

Hypractive marks the focused window with a dot at the top-right corner of its border.

![Two terminals with identical borders. Only the focused terminal on the right has an amber dot.](images/overview.png)

## Install

```sh
hyprpm update
hyprpm add https://github.com/sh224/hypractive
hyprpm enable hypractive
```

## Configure

Add this to `hyprland.lua` (Hyprland 0.57.2). The settings below show the defaults.
If you already run `hyprpm reload` at startup, skip the first line.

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
end
```

At zero offset, the dot sits on the outer corner of the border. Negative X moves it left;
negative Y moves it down. Size, offsets and rounding use logical pixels (−32768 to 32767);
sizes below 1 become 1.

## Examples

The overview uses **Classic dot**. All screenshots use Base16 Default Dark: a `#181818`
desktop, `#282828` terminals and opaque 16 px borders set to `#383838`. Shadows and blur are off.

| Classic dot | Embedded dot |
| :---: | :---: |
| ![Amber circle overlapping a rounded corner](images/classic.png) | ![Small rounded square inside the border](images/embedded.png) |
| **Corner bracket** | **Corner accent** |
| ![Thin amber bracket outside a square corner](images/bracket.png) | ![Amber filling the space outside a rounded corner](images/accent.png) |

Expand an example and use it in place of `hl.config(...)` above. Each example
also sets Hyprland's border width and window rounding.

<details>
<summary>Classic dot: overlap a rounded corner</summary>

```lua
hl.config({
    general = { border_size = 16 },
    decoration = { rounding = 8, rounding_power = 2 },
    plugin = { hypractive = {
        dot_size = 18,
        dot_color = "#f7ca88ff",
        dot_offset_x = -6,
        dot_offset_y = -6,
        dot_rounding = 9,
        decorate_under = false,
    } },
})
```

</details>

<details>
<summary>Embedded dot: center it in the border</summary>

```lua
hl.config({
    general = { border_size = 16 },
    decoration = { rounding = 0, rounding_power = 2 },
    plugin = { hypractive = {
        dot_size = 10,
        dot_color = "#f7ca88ff",
        dot_offset_x = -8,
        dot_offset_y = -8,
        dot_rounding = 3,
        decorate_under = false,
    } },
})
```

</details>

<details>
<summary>Corner bracket: extend 3 px past the border</summary>

```lua
hl.config({
    general = { border_size = 16 },
    decoration = { rounding = 0 },
    plugin = { hypractive = {
        dot_size = 18,
        dot_color = "#f7ca88ff",
        dot_offset_x = -6,
        dot_offset_y = -6,
        dot_rounding = 0,
        decorate_under = true,
    } },
})
```

</details>

<details>
<summary>Corner accent: fill the curve from behind</summary>

```lua
hl.config({
    general = { border_size = 16 },
    decoration = { rounding = 8, rounding_power = 2 },
    plugin = { hypractive = {
        dot_size = 24,
        dot_color = "#f7ca88ff",
        dot_offset_x = -12,
        dot_offset_y = -12,
        dot_rounding = 0,
        decorate_under = true,
    } },
})
```

</details>

## Window rules

Use `hypractive:<option>` for any of the seven options in `hl.window_rule`.
These optional rules hide the dot on grouped windows and change its size and color
on workspace 3.

```lua
if hl.get_config("plugin.hypractive.enabled") ~= nil then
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

The last matching rule wins per option, even over global `enabled = false`.
Invalid values log a warning on match and fall back to the global setting.
Hyprland's `decorate = false` always wins. Launch rules in `hl.exec_cmd` are unsupported.

**Upgrading:** Remove `decorate_grouped` and `decorate_floating`. To hide the dot,
use the group rule above or change its match to `{ float = true }`.
