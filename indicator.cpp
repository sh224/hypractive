#include "indicator.hpp"

#include <algorithm>
#include <cmath>

#include <hyprland/src/desktop/state/FocusState.hpp>
#include <hyprland/src/desktop/view/window/Window.hpp>
#include <hyprland/src/desktop/view/window/WindowPresentation.hpp>
#include <hyprland/src/render/Renderer.hpp>
#include <hyprland/src/render/WindowRenderPresentation.hpp>
#include <hyprland/src/render/pass/RectPassElement.hpp>

// Tag native rectangles so unloading removes only this plugin's queued elements.
class CIndicatorPassElement final : public CRectPassElement {
  public:
    using CRectPassElement::CRectPassElement;
    const char* passName() override {
        return CIndicator::PASS_NAME;
    }

    // Hyprland's rounded opaque region can hide pixels outside the scaled indicator.
    CRegion opaqueRegion(Render::CRenderContext&) override {
        return {};
    }
};

CIndicator::CIndicator(const PHLWINDOW& window) : IHyprWindowDecoration(window), m_settings(settingsFor(window)) {}

void CIndicator::updateRules(const PHLWINDOW& window) {
    const auto settings = settingsFor(window);
    if (settings == m_settings)
        return;

    m_settings = settings;
    updateWindow(window);
}

bool CIndicator::shouldDecorate(const PHLWINDOW& window) const {
    return validMapped(window) && m_settings.enabled && window->m_ruleApplicator->decorate().valueOrDefault();
}

bool CIndicator::shouldDraw(const PHLWINDOW& window) const {
    return window && window == Desktop::focusState()->window() && shouldDecorate(window);
}

CBox CIndicator::indicatorBox(const PHLWINDOW& window) const {
    const auto border = window->presentation().decoration(DECORATION_BORDER);
    const auto frame  = border ? g_pDecorationPositioner->getWindowDecorationBox(border.get()) : CBox{};
    // Hyprland drops the frame geometry before taking a closing window's snapshot.
    if (frame.empty())
        return {};

    const double size = std::max<int64_t>(1, m_settings.size);
    const double x    = Layout::edgeLeft(m_settings.corner) ? frame.x + m_settings.insetX : frame.x + frame.w - m_settings.insetX;
    const double y    = Layout::edgeTop(m_settings.corner) ? frame.y + m_settings.insetY : frame.y + frame.h - m_settings.insetY;
    return {x - size * 0.5, y - size * 0.5, size, size};
}

CBox CIndicator::presentedIndicatorBox(const PHLWINDOW& window, const Render::SWindowRenderPresentation& presentation) const {
    return indicatorBox(window).translate(presentation.workspaceOffset + presentation.floatingOffset);
}

CIndicator::~CIndicator() {
    damageEntire();
}

SDecorationPositioningInfo CIndicator::getPositioningInfo() {
    return {
        .policy         = DECORATION_POSITION_ABSOLUTE,
        .edges          = DECORATION_EDGE_BOTTOM | DECORATION_EDGE_LEFT | DECORATION_EDGE_RIGHT | DECORATION_EDGE_TOP,
        .desiredExtents = m_extents,
    };
}

eDecorationLayer CIndicator::getDecorationLayer() {
    return m_settings.under ? DECORATION_LAYER_UNDER : DECORATION_LAYER_OVER;
}

void CIndicator::draw(Render::CRenderContext& ctx, PHLMONITOR monitor, const float& alpha, const Render::SWindowRenderPresentation& presentation) {
    const auto window = owningWindow();
    if (alpha <= 0.F || !shouldDraw(window))
        return;

    const auto                  logicalBox = presentedIndicatorBox(window, presentation);
    const double                scale      = monitor->scale();
    CRectPassElement::SRectData data{};
    data.box = logicalBox.copy().translate(-monitor->position()).scale(scale).round();
    // Fractional scaling can round a tiny indicator to zero physical pixels.
    const auto diameter = std::min(data.box.w, data.box.h);
    if (diameter < 1)
        return;

    if (!presentation.workspaceScene && !ctx.readOnlyEffects())
        m_lastLogicalBox = logicalBox;

    data.color = CHyprColor{static_cast<uint64_t>(m_settings.color)};
    data.color.a *= alpha;

    // On one- and two-pixel indicators the rounding shader can fade out every pixel.
    if (diameter > 2) {
        const auto configured = m_settings.rounding;
        const auto radius     = configured < 0 ? window->presentation().rounding() : configured;
        data.round            = std::round(std::min(radius * scale, diameter * 0.5));
        data.roundingPower    = window->presentation().roundingPower();
    }

    g_pHyprRenderer->addPassElement(ctx, makeUnique<CIndicatorPassElement>(data));
}

void CIndicator::updateWindow(PHLWINDOW window) {
    damageEntire();

    // The border has its new geometry only after Hyprland has positioned the decorations.
    auto        box = shouldDecorate(window) ? indicatorBox(window) : CBox{};
    SBoxExtents extents{};
    if (!box.empty())
        extents.addExtents(box.extentsFrom(window->getWindowMainSurfaceBox()));
    if (extents != m_extents) {
        m_extents = extents;
        g_pDecorationPositioner->repositionDeco(this);
    }
}

void CIndicator::damageEntire() {
    const auto window = owningWindow();
    CBox       current;
    if (shouldDraw(window))
        current = presentedIndicatorBox(window, window->presentation().renderPresentation());

    if (!m_lastLogicalBox.empty() && m_lastLogicalBox != current) {
        g_pHyprRenderer->damageBox(m_lastLogicalBox.copy().expand(2));
        m_lastLogicalBox = {};
    }
    if (!current.empty())
        g_pHyprRenderer->damageBox(current.expand(2));
}
