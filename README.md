# hypractive

Hypractive is a Hyprland plugin that highlights the top-right corner of the focused window.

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

At zero offset, the indicator is centered on the outer corner of the border. Negative X moves it left;
negative Y moves it down. Size, offsets and rounding use logical pixels (−32768 to 32767);
sizes below 1 become 1.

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
<summary>Embedded dot</summary>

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
<summary>Corner bracket</summary>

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
<summary>Corner accent</summary>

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
These optional rules hide the indicator on grouped windows and change its size and color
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

The last matching rule wins per option and can override global settings, including
`enabled = false`. Hyprland's `decorate = false` always hides the indicator.

<details>
<summary>Upgrading from Hypractive 1.0 to 2.0</summary>

Remove `decorate_grouped` and `decorate_floating`. Window rules replace both options.

To hide the indicator on grouped windows, use the first rule above. For floating
windows, change the match to `{ float = true }`.

</details>
