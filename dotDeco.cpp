#include "dotDeco.hpp"

#include <algorithm>

#include <hyprland/src/Compositor.hpp>
#include <hyprland/src/desktop/state/FocusState.hpp>
#include <hyprland/src/desktop/view/window/Window.hpp>
#include <hyprland/src/desktop/view/window/WindowGroupMembership.hpp>
#include <hyprland/src/desktop/view/window/WindowPresentation.hpp>
#include <hyprland/src/render/Renderer.hpp>
#include <hyprutils/memory/Casts.hpp>
#include "DotPassElement.hpp"
#include "globals.hpp"

using namespace Hyprutils::Memory;
using namespace Render::GL;

CHyprdot::CHyprdot(PHLWINDOW pWindow) : IHyprWindowDecoration(pWindow), m_pWindow(pWindow) {
    ;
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

void CHyprdot::onPositioningReply(const SDecorationPositioningReply& reply) {
    m_bAssignedGeometry = reply.assignedGeometry;
}

uint64_t CHyprdot::getDecorationFlags() {
    return DECORATION_PART_OF_MAIN_WINDOW;
}

eDecorationLayer CHyprdot::getDecorationLayer() {
    const auto PUNDER = vars.decorateUnder->value();
    if (PUNDER) {
        return DECORATION_LAYER_UNDER;
    }
    return DECORATION_LAYER_OVER;
}

std::string CHyprdot::getDisplayName() {
    return "Hyprdot";
}

void CHyprdot::draw(Render::CRenderContext& ctx, PHLMONITOR pMonitor, const float& a, const Render::SWindowRenderPresentation& presentation) {
    const auto PENABLED = vars.enabled->value();
    if (!validMapped(m_pWindow) || !PENABLED)
        return;

    const auto PWINDOW = m_pWindow.lock();

    if (!PWINDOW->m_ruleApplicator->decorate().valueOrDefault())
        return;

    const auto PDFLOAT = vars.decorateFloating->value();
    const auto PDGROUP = vars.decorateGrouped->value();
    if (!PDFLOAT && PWINDOW->isFloating())
        return;
    if (!PDGROUP && PWINDOW->grouping().group())
        return;

    CDotPassElement::SDotData data;
    data.deco = this;

    ctx.m_pass.add(makeUnique<CDotPassElement>(data));
}

void CHyprdot::drawPass(Render::CRenderContext& ctx, PHLMONITOR pMonitor, const float& a) {
    const auto PWINDOW = m_pWindow.lock();
    if (PWINDOW != Desktop::focusState()->window())
        return;

    const auto PWORKSPACE      = PWINDOW->m_workspace;
    const auto WORKSPACEOFFSET = PWORKSPACE && !(PWINDOW->m_state & Desktop::View::WINDOW_STATE_PINNED) ? PWORKSPACE->m_renderOffset->value() : Vector2D();

    CBox       fullBox = m_bAssignedGeometry;
    fullBox.translate(g_pDecorationPositioner->getEdgeDefinedPoint(DECORATION_EDGE_BOTTOM | DECORATION_EDGE_LEFT | DECORATION_EDGE_RIGHT | DECORATION_EDGE_TOP, m_pWindow.lock()));
    fullBox.translate(PWINDOW->presentation().floatingOffset() - pMonitor->m_position + WORKSPACEOFFSET);

    const auto   PSIZE = vars.dotSize->value();
    const auto   POFFX = vars.dotOffsetX->value();
    const auto   POFFY = vars.dotOffsetY->value();

    const double size = (double)std::max<long>(1, PSIZE);
    const double x    = fullBox.x + fullBox.w - size * 0.5 + POFFX;
    const double y    = fullBox.y - size * 0.5 - POFFY;
    const CBox   box  = {x, y, size, size};

    m_bLastRelativeBox = box;

    const auto PCOLOR = CHyprColor{static_cast<uint64_t>(vars.dotColor->value())};
    const auto PROUND = vars.dotRounding->value();

    int        rounding = (PROUND < 0) ? PWINDOW->presentation().rounding() : PROUND;

    g_pHyprOpenGL->renderRect(ctx, box, CHyprColor(PCOLOR), {.round = rounding, .roundingPower = PWINDOW->presentation().roundingPower()});
}

eDecorationType CHyprdot::getDecorationType() {
    return DECORATION_CUSTOM;
}

void CHyprdot::updateWindow(PHLWINDOW pWindow) {
    damageEntire();
}

void CHyprdot::damageEntire() {
    CBox dm = m_bLastRelativeBox.copy().expand(2);
    g_pHyprRenderer->damageBox(dm);
}
