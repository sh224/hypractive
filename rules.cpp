#include "rules.hpp"

#include <algorithm>
#include <cmath>
#include <format>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_set>
#include <variant>

#include <hyprland/src/config/shared/parserUtils/ParserUtils.hpp>
#include <hyprland/src/debug/log/Logger.hpp>
#include <hyprland/src/desktop/rule/Engine.hpp>
#include <hyprland/src/desktop/rule/windowRule/WindowRule.hpp>
#include <hyprland/src/event/EventBus.hpp>
#include <hyprutils/string/Numeric.hpp>
#include <hyprutils/string/String.hpp>
#include "globals.hpp"

using namespace Desktop::Rule;

namespace {
    std::optional<int64_t> parseBool(std::string_view raw) {
        if (raw == "true" || raw == "1")
            return 1;
        if (raw == "false" || raw == "0")
            return 0;
        return std::nullopt;
    }

    std::optional<int64_t> parseColor(std::string_view raw) {
        // Hyprland 0.57.2 converts comma-form alpha to an integer without checking its range.
        if (raw.starts_with("rgba(") && raw.ends_with(')') && raw.contains(',')) {
            const auto start = raw.rfind(',') + 1;
            const auto alpha = Hyprutils::String::strToNumber<float>(Hyprutils::String::trim(raw.substr(start, raw.size() - start - 1)));
            if (!alpha || !std::isfinite(*alpha) || *alpha < 0 || *alpha > 1)
                return std::nullopt;
        }

        const auto value = Config::ParserUtils::parseColor(raw);
        if (value && *value >= 0 && *value <= UINT32_MAX)
            return *value;
        return std::nullopt;
    }

    std::optional<int64_t> parsePixels(std::string_view raw) {
        if (const auto pixels = Hyprutils::String::strToNumber<int16_t>(raw))
            return *pixels;
        return std::nullopt;
    }

    struct SEffect {
        const char*                                                 name;
        std::variant<bool SDotSettings::*, int64_t SDotSettings::*> field;
        std::optional<int64_t> (*parse)(std::string_view);
        CWindowRuleEffectContainer::storageType id = 0;
    };

    SEffect effects[] = {
        {"hypractive:enabled", &SDotSettings::enabled, parseBool},        {"hypractive:dot_size", &SDotSettings::size, parsePixels},
        {"hypractive:dot_offset_x", &SDotSettings::offsetX, parsePixels}, {"hypractive:dot_offset_y", &SDotSettings::offsetY, parsePixels},
        {"hypractive:dot_color", &SDotSettings::color, parseColor},       {"hypractive:dot_rounding", &SDotSettings::rounding, parsePixels},
        {"hypractive:decorate_under", &SDotSettings::under, parseBool},
    };
    std::unordered_set<std::string> warnings;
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
    static auto reload = Event::bus()->m_events.config.preReload.listen([] { warnings.clear(); });
}

SDotSettings settingsFor(const PHLWINDOW& window) {
    const SDotSettings defaults{vars.enabled->value(),  vars.dotSize->value(),     vars.dotOffsetX->value(),   vars.dotOffsetY->value(),
                                vars.dotColor->value(), vars.dotRounding->value(), vars.decorateUnder->value()};
    auto               settings = defaults;

    // 0.57.2 clears custom properties on partial updates without reapplying earlier
    // matches. Use the compositor's matchers in registration order on rule changes.
    for (const auto& entry : ruleEngine()->rules()) {
        if (entry->type() != RULE_TYPE_WINDOW || entry->isExecRule())
            continue;

        auto& rule    = static_cast<CWindowRule&>(*entry);
        bool  matched = false;
        for (const auto& item : rule.effects()) {
            if (item.key <= WINDOW_RULE_EFFECT_LAST_STATIC)
                continue;
            const auto effect = std::ranges::find(effects, item.key, &SEffect::id);
            if (effect == std::end(effects))
                continue;
            if (!matched && !rule.matches(window))
                break;
            matched = true;

            const auto value = effect->parse(item.raw);
            if (!value) {
                const std::string_view name    = rule.name().empty() ? "<anonymous>" : std::string_view{rule.name()};
                const auto             message = std::format("[hypractive] Rule '{}': invalid {} value '{}'; using global setting", name, effect->name, item.raw);
                if (warnings.insert(message).second)
                    LOG(Log::WARN, "{}", message);
            }

            std::visit([&](auto field) { settings.*field = value.value_or(defaults.*field); }, effect->field);
        }
    }
    return settings;
}
