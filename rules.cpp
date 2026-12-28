#include "rules.hpp"

#include <algorithm>
#include <cmath>
#include <format>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_set>

#include <hyprland/src/config/shared/parserUtils/ParserUtils.hpp>
#include <hyprland/src/debug/log/Logger.hpp>
#include <hyprland/src/desktop/rule/Engine.hpp>
#include <hyprland/src/desktop/rule/windowRule/WindowRule.hpp>
#include <hyprland/src/event/EventBus.hpp>
#include <hyprutils/string/Numeric.hpp>
#include <hyprutils/string/String.hpp>

using namespace Desktop::Rule;

std::optional<Layout::eRectCorner> parseCorner(std::string_view raw) {
    if (raw == "top_left")
        return Layout::CORNER_TOPLEFT;
    if (raw == "top_right")
        return Layout::CORNER_TOPRIGHT;
    if (raw == "bottom_left")
        return Layout::CORNER_BOTTOMLEFT;
    if (raw == "bottom_right")
        return Layout::CORNER_BOTTOMRIGHT;
    return std::nullopt;
}

namespace {
    std::optional<bool> parseBool(std::string_view raw) {
        if (raw == "true" || raw == "1")
            return true;
        if (raw == "false" || raw == "0")
            return false;
        return std::nullopt;
    }

    std::optional<int64_t> parseColor(std::string_view raw) {
        // Hyprland 0.57.2 converts comma-form alpha to an integer without checking its range.
        if (raw.starts_with("rgba(") && raw.ends_with(')') && raw.contains(',')) {
            auto channel = raw.substr(raw.rfind(',') + 1);
            channel.remove_suffix(1);
            const auto alpha = Hyprutils::String::strToNumber<float>(Hyprutils::String::trim(channel));
            if (!alpha || !std::isfinite(*alpha) || *alpha < 0 || *alpha > 1)
                return std::nullopt;
        }

        const auto value = Config::ParserUtils::parseColor(raw);
        if (value && *value >= 0 && *value <= UINT32_MAX)
            return *value;
        return std::nullopt;
    }

    constexpr auto parsePixels = Hyprutils::String::strToNumber<int16_t>;

    template <auto field, auto parse>
    bool applyValue(SIndicatorSettings& settings, const SIndicatorSettings& defaults, std::string_view raw) {
        const auto value = parse(raw);
        settings.*field  = value ? *value : defaults.*field;
        return value.has_value();
    }

    struct SEffect {
        const char* name;
        bool (*apply)(SIndicatorSettings&, const SIndicatorSettings&, std::string_view);
        SWindowRuleEffect::storageType id = 0;
    };

    SEffect effects[] = {
        {.name = "hypractive:enabled", .apply = applyValue<&SIndicatorSettings::enabled, parseBool>},
        {.name = "hypractive:corner", .apply = applyValue<&SIndicatorSettings::corner, parseCorner>},
        {.name = "hypractive:size", .apply = applyValue<&SIndicatorSettings::size, parsePixels>},
        {.name = "hypractive:inset_x", .apply = applyValue<&SIndicatorSettings::insetX, parsePixels>},
        {.name = "hypractive:inset_y", .apply = applyValue<&SIndicatorSettings::insetY, parsePixels>},
        {.name = "hypractive:color", .apply = applyValue<&SIndicatorSettings::color, parseColor>},
        {.name = "hypractive:rounding", .apply = applyValue<&SIndicatorSettings::rounding, parsePixels>},
        {.name = "hypractive:decorate_under", .apply = applyValue<&SIndicatorSettings::under, parseBool>},
    };

    void warnInvalidValue(std::string_view rule, const char* option, std::string_view raw) {
        static std::unordered_set<std::string> warnings;
        static auto                            reload = Event::bus()->m_events.config.preReload.listen([] { warnings.clear(); });
        const auto message = std::format("[hypractive] Rule '{}': invalid {} value '{}'; using global setting", rule.empty() ? "<anonymous>" : rule, option, raw);
        if (warnings.insert(message).second)
            LOG(Log::WARN, "{}", message);
    }

    void applyRule(CWindowRule& rule, const PHLWINDOW& window, SIndicatorSettings& settings, const SIndicatorSettings& defaults) {
        bool matched = false;
        for (const auto& item : rule.effects()) {
            if (item.key <= WINDOW_RULE_EFFECT_LAST_STATIC)
                continue;
            const auto effect = std::ranges::find(effects, item.key, &SEffect::id);
            if (effect == std::end(effects))
                continue;
            if (!matched && !rule.matches(window))
                return;
            matched = true;

            if (!effect->apply(settings, defaults, item.raw))
                warnInvalidValue(rule.name(), effect->name, item.raw);
        }
    }
}

void unregisterEffects() {
    for (auto& effect : effects) {
        if (effect.id)
            windowEffects()->unregisterEffect(effect.id);
        effect.id = 0;
    }
}

void registerEffects() {
    const auto registry = windowEffects();
    for (auto& effect : effects) {
        if (!registry->get(effect.name))
            effect.id = registry->registerEffect(effect.name);
        if (!effect.id) {
            unregisterEffects();
            throw std::runtime_error(std::string{"[hypractive] Failed to register "} + effect.name);
        }
    }
}

SIndicatorSettings settingsFor(const PHLWINDOW& window) {
    const SIndicatorSettings defaults;
    auto                     settings = defaults;

    // 0.57.2 clears custom properties on partial updates without reapplying earlier
    // matches. Use the compositor's matchers in registration order on rule changes.
    for (const auto& entry : ruleEngine()->rules()) {
        if (entry->type() == RULE_TYPE_WINDOW && !entry->isExecRule())
            applyRule(static_cast<CWindowRule&>(*entry), window, settings, defaults);
    }
    return settings;
}
