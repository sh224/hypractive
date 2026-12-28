# hypractive

Hypractive is a Hyprland plugin that highlights a configurable corner of the focused window.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="images/dark/overview.png">
  <img src="images/light/overview.png" alt="A dot marks the top-right corner of the focused terminal on the left.">
</picture>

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

The overview uses `inset_x = 3` and `inset_y = 3` to center the dot on the rounded border.
All screenshots use amber (`#9a6700ff` in light mode, `#d29922ff` in dark mode).

Available corners: `top_left`, `top_right`, `bottom_left`, `bottom_right`.
At zero inset, the indicator is centered on the selected outer corner of the border.
Positive insets move it inward; negative insets move it outward.
Hypractive also works with borderless windows (`general.border_size = 0`).

Size, insets and rounding use logical pixels (−32768 to 32767). Sizes below 1 become 1.

## Examples

| Classic dot | Embedded dot |
| :---: | :---: |
| <picture><source media="(prefers-color-scheme: dark)" srcset="images/dark/classic.png"><img src="images/light/classic.png" alt="Amber circle overlapping a rounded corner"></picture> | <picture><source media="(prefers-color-scheme: dark)" srcset="images/dark/embedded.png"><img src="images/light/embedded.png" alt="Small rounded square inside the border"></picture> |
| **Corner bracket** | **Corner accent** |
| <picture><source media="(prefers-color-scheme: dark)" srcset="images/dark/bracket.png"><img src="images/light/bracket.png" alt="Thin amber bracket outside a square corner"></picture> | <picture><source media="(prefers-color-scheme: dark)" srcset="images/dark/accent.png"><img src="images/light/accent.png" alt="Amber filling the space outside a rounded corner"></picture> |
| **Inset dot** | **Bottom-left dot** |
| <picture><source media="(prefers-color-scheme: dark)" srcset="images/dark/inset.png"><img src="images/light/inset.png" alt="Amber dot inside the top-right corner of a thin border"></picture> | <picture><source media="(prefers-color-scheme: dark)" srcset="images/dark/bottom-left.png"><img src="images/light/bottom-left.png" alt="The same dot inside the bottom-left corner"></picture> |

### Configuration

<details>
<summary>Classic dot</summary>

```lua
hl.config({
    general = { border_size = 3 },
    decoration = { rounding = 8, rounding_power = 2 },
    plugin = { hypractive = {
        corner = "top_right",
        size = 18,
        color = "#9a6700ff", -- dark: "#d29922ff"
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
        corner = "top_right",
        size = 10,
        color = "#9a6700ff", -- dark: "#d29922ff"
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
    general = { border_size = 3 },
    decoration = { rounding = 0 },
    plugin = { hypractive = {
        corner = "top_right",
        size = 18,
        color = "#9a6700ff", -- dark: "#d29922ff"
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
    general = { border_size = 3 },
    decoration = { rounding = 8, rounding_power = 2 },
    plugin = { hypractive = {
        corner = "top_right",
        size = 24,
        color = "#9a6700ff", -- dark: "#d29922ff"
        inset_x = 12,
        inset_y = 12,
        rounding = 0,
        decorate_under = true,
    } },
})
```

</details>

<details>
<summary>Inset dot and bottom-left dot</summary>

```lua
hl.config({
    general = { border_size = 3 },
    decoration = { rounding = 10, rounding_power = 2 },
    plugin = { hypractive = {
        corner = "top_right", -- or "bottom_left"
        size = 7,
        color = "#9a6700ff", -- dark: "#d29922ff"
        inset_x = 10,
        inset_y = 10,
        rounding = 4,
        decorate_under = false,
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
<summary>Upgrading to Hypractive 4.0</summary>

Replace `offset_x` and `offset_y` with `inset_x` and `inset_y` in global settings
and window rules. To keep the same position, leave `corner` at `top_right` and
reverse the sign of each value:

- `offset_x = -6` becomes `inset_x = 6`.
- `["hypractive:offset_y"] = 4` becomes `["hypractive:inset_y"] = -4`.

The default color is now opaque white (`#ffffffff`). To keep the 3.0 default,
set `color = "#0000aaff"`.

If upgrading from 1.0 or 2.0, also remove the `dot_` prefix. For example,
`dot_size` becomes `size` and `hypractive:dot_color` becomes `hypractive:color`.
`enabled` and `decorate_under` are unchanged.

If upgrading from 1.0, also remove `decorate_grouped` and `decorate_floating`.
Use the first rule above to hide the indicator on grouped windows, or change
the match to `{ float = true }` for floating windows.

</details>
