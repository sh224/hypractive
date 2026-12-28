# hypractive

Hypractive is a Hyprland plugin that highlights a configurable corner of the focused window.

![Hypractive marks the focused window with a customizable indicator, shown here as an amber dot on the left window.](images/overview.png)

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
                corner = "top_right",
                size = 10,
                color = "#ffffffff",    -- RGBA; follows window opacity
                inset_x = 0,            -- positive: inward
                inset_y = 0,            -- positive: inward
                rounding = -1,          -- negative: window rounding; 0: square
                decorate_under = false, -- true: behind the window
            },
        },
    })
end
```

Available corners: `top_left`, `top_right`, `bottom_left`, `bottom_right`.

At zero inset, the indicator is centered on the selected outer corner of the border.
Positive insets move it inward; negative insets move it outward.

Size, insets and rounding use logical pixels (−32768 to 32767). Sizes below 1 become 1.

## Examples

| Classic dot | Embedded dot |
| :---: | :---: |
| ![Amber circle overlapping a rounded corner](images/classic.png) | ![Small rounded square inside the border](images/embedded.png) |
| **Corner bracket** | **Corner accent** |
| ![Thin amber bracket outside a square corner](images/bracket.png) | ![Amber filling the space outside a rounded corner](images/accent.png) |

### Configuration

<details>
<summary>Classic dot</summary>

```lua
hl.config({
    general = { border_size = 16 },
    decoration = { rounding = 8, rounding_power = 2 },
    plugin = { hypractive = {
        size = 18,
        color = "#f7ca88ff",
        inset_x = 6,
        inset_y = 6,
        rounding = 9,
        decorate_under = false,
    } },
})
```

</details>

<details>
<summary>Embedded dot</summary>

```lua
hl.config({
    general = { border_size = 16 },
    decoration = { rounding = 0, rounding_power = 2 },
    plugin = { hypractive = {
        size = 10,
        color = "#f7ca88ff",
        inset_x = 8,
        inset_y = 8,
        rounding = 3,
        decorate_under = false,
    } },
})
```

</details>

<details>
<summary>Corner bracket</summary>

```lua
hl.config({
    general = { border_size = 16 },
    decoration = { rounding = 0 },
    plugin = { hypractive = {
        size = 18,
        color = "#f7ca88ff",
        inset_x = 6,
        inset_y = 6,
        rounding = 0,
        decorate_under = true,
    } },
})
```

</details>

<details>
<summary>Corner accent</summary>

```lua
hl.config({
    general = { border_size = 16 },
    decoration = { rounding = 8, rounding_power = 2 },
    plugin = { hypractive = {
        size = 24,
        color = "#f7ca88ff",
        inset_x = 12,
        inset_y = 12,
        rounding = 0,
        decorate_under = true,
    } },
})
```

</details>

## Window rules

Use `hypractive:<option>` to override any setting in `hl.window_rule`.
These optional rules hide the indicator on grouped windows and change its corner,
size and color on workspace 3.

```lua
if hl.get_config("plugin.hypractive.enabled") ~= nil then
    hl.window_rule({
        match = { group = true },
        ["hypractive:enabled"] = false,
    })

    hl.window_rule({
        match = { workspace = "3" },
        ["hypractive:corner"] = "bottom_right",
        ["hypractive:size"] = 14,
        ["hypractive:color"] = "#ff8800ff",
    })
end
```

The last matching rule wins per option and can override global settings, including
`enabled = false`. Hyprland's `decorate = false` always hides the indicator.

<details>
<summary>Upgrading to Hypractive 3.0</summary>

Remove the `dot_` prefix from global settings and window rules. For example,
`dot_size` becomes `size` and `hypractive:dot_color` becomes `hypractive:color`.
`enabled` and `decorate_under` are unchanged.

If upgrading from 1.0, also remove `decorate_grouped` and `decorate_floating`.
Use the first rule above to hide the indicator on grouped windows, or change
the match to `{ float = true }` for floating windows.

</details>
