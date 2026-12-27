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

CHyprdot::~CHyprdot() {
    damageEntire();
}

SDecorationPositioningInfo CHyprdot::getPositioningInfo() {
    SDecorationPositioningInfo info;
    info.policy         = DECORATION_POSITION_STICKY;
    info.edges          = DECORATION_EDGE_BOTTOM | DECORATION_EDGE_LEFT | DECORATION_EDGE_RIGHT | DECORATION_EDGE_TOP;
    info.priority       = 9999;
    info.desiredExtents = {{0, 0}, {0, 0}};

    return info;
}

eDecorationLayer CHyprdot::getDecorationLayer() {
    return vars.decorateUnder->value() ? DECORATION_LAYER_UNDER : DECORATION_LAYER_OVER;
}

void CHyprdot::draw(Render::CRenderContext& ctx, PHLMONITOR monitor, const float& alpha, const Render::SWindowRenderPresentation& presentation) {
    const auto window = owningWindow();
    if (alpha <= 0.F || !shouldDecorate(window) || window != Desktop::focusState()->window())
        return;

    CBox frame = m_bAssignedGeometry;
    frame.translate(g_pDecorationPositioner->getEdgeDefinedPoint(DECORATION_EDGE_BOTTOM | DECORATION_EDGE_LEFT | DECORATION_EDGE_RIGHT | DECORATION_EDGE_TOP, window));
    frame.translate(presentation.workspaceOffset + presentation.floatingOffset);

    const double                size       = std::max<Config::INTEGER>(1, vars.dotSize->value());
    const CBox                  logicalBox = {frame.x + frame.w - size * 0.5 + vars.dotOffsetX->value(), frame.y - size * 0.5 - vars.dotOffsetY->value(), size, size};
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

void CHyprdot::updateWindow(PHLWINDOW pWindow) {
    damageEntire();
}

void CHyprdot::damageEntire() {
    CBox dm = m_bLastRelativeBox.copy().expand(2);
    g_pHyprRenderer->damageBox(dm);
}
