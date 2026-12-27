#include "dotDeco.hpp"

#include <algorithm>
#include <cmath>

#include <hyprland/src/desktop/state/FocusState.hpp>
#include <hyprland/src/desktop/view/window/Window.hpp>
#include <hyprland/src/desktop/view/window/WindowGroupMembership.hpp>
#include <hyprland/src/desktop/view/window/WindowPresentation.hpp>
#include <hyprland/src/render/Renderer.hpp>
#include <hyprland/src/render/WindowRenderPresentation.hpp>
#include <hyprland/src/render/pass/RectPassElement.hpp>
#include "globals.hpp"

// Tag native rectangles so unloading removes only this plugin's queued elements.
class CDotPassElement final : public CRectPassElement {
  public:
    using CRectPassElement::CRectPassElement;
    const char* passName() override {
        return CHyprdot::PASS_NAME;
    }
};

static bool shouldDecorate(const PHLWINDOW& window) {
    if (!validMapped(window) || !vars.enabled->value())
        return false;

    if (!window->m_ruleApplicator->decorate().valueOrDefault())
        return false;

    if (!vars.decorateFloating->value() && window->isFloating())
        return false;
    if (!vars.decorateGrouped->value() && window->grouping().group())
        return false;

    return true;
}

static CBox dotBox(const PHLWINDOW& window) {
    const auto border = window->presentation().decoration(DECORATION_BORDER);
    const auto frame  = border ? g_pDecorationPositioner->getWindowDecorationBox(border.get()) : CBox{};
    // Hyprland drops the frame geometry before taking a closing window's snapshot.
    if (frame.empty())
        return {};

    const double size = std::max<Config::INTEGER>(1, vars.dotSize->value());
    return {frame.x + frame.w - size * 0.5 + vars.dotOffsetX->value(), frame.y - size * 0.5 - vars.dotOffsetY->value(), size, size};
}

static CBox presentedDotBox(const PHLWINDOW& window, const Render::SWindowRenderPresentation& presentation) {
    return dotBox(window).translate(presentation.workspaceOffset + presentation.floatingOffset);
}

CHyprdot::~CHyprdot() {
    damageEntire();
}

SDecorationPositioningInfo CHyprdot::getPositioningInfo() {
    return {
        .policy         = DECORATION_POSITION_ABSOLUTE,
        .edges          = DECORATION_EDGE_BOTTOM | DECORATION_EDGE_LEFT | DECORATION_EDGE_RIGHT | DECORATION_EDGE_TOP,
        .desiredExtents = m_extents,
    };
}

eDecorationLayer CHyprdot::getDecorationLayer() {
    return vars.decorateUnder->value() ? DECORATION_LAYER_UNDER : DECORATION_LAYER_OVER;
}

void CHyprdot::draw(Render::CRenderContext& ctx, PHLMONITOR monitor, const float& alpha, const Render::SWindowRenderPresentation& presentation) {
    const auto window = owningWindow();
    if (alpha <= 0.F || !shouldDecorate(window) || window != Desktop::focusState()->window())
        return;

    const auto                  logicalBox = presentedDotBox(window, presentation);
    const double                scale      = monitor->scale();
    CRectPassElement::SRectData data{};
    data.box = logicalBox.copy().translate(-monitor->position()).scale(scale).round();
    // Fractional scaling can round a tiny indicator to zero physical pixels.
    const auto diameter = std::min(data.box.w, data.box.h);
    if (diameter < 1)
        return;

    m_bLastRelativeBox = logicalBox.copy().translate(-monitor->position());
    data.color         = CHyprColor{static_cast<uint64_t>(vars.dotColor->value())};
    data.color.a *= alpha;

    // On one- and two-pixel dots the rounding shader can fade out every pixel.
    if (diameter > 2) {
        const auto configured = vars.dotRounding->value();
        const auto radius     = configured < 0 ? window->presentation().rounding() : configured;
        data.round            = std::round(std::min(radius * scale, diameter * 0.5));
        data.roundingPower    = window->presentation().roundingPower();
    }

    g_pHyprRenderer->addPassElement(ctx, makeUnique<CDotPassElement>(data));
}

void CHyprdot::updateWindow(PHLWINDOW window) {
    damageEntire();

    // The border has its new geometry only after Hyprland has positioned the decorations.
    auto        box = shouldDecorate(window) ? dotBox(window) : CBox{};
    SBoxExtents extents{};
    if (!box.empty())
        extents.addExtents(box.extentsFrom(window->getWindowMainSurfaceBox()));
    if (extents != m_extents) {
        m_extents = extents;
        g_pDecorationPositioner->repositionDeco(this);
    }
}

void CHyprdot::damageEntire() {
    CBox dm = m_bLastRelativeBox.copy().expand(2);
    g_pHyprRenderer->damageBox(dm);
}
