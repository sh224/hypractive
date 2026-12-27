#include "DotPassElement.hpp"
#include <hyprland/src/render/OpenGL.hpp>
#include <hyprland/src/render/Renderer.hpp>
#include "dotDeco.hpp"

using namespace Render::GL;

CDotPassElement::CDotPassElement(const CDotPassElement::SDotData& data_) : data(data_) {
    ;
}

std::vector<UP<IPassElement>> CDotPassElement::draw(Render::CRenderContext& ctx) {
    data.deco->drawPass(ctx, ctx.m_data.pMonitor.lock(), data.a);
    return {};
}

bool CDotPassElement::needsLiveBlur(Render::CRenderContext&) {
    return false;
}

bool CDotPassElement::needsPrecomputeBlur(Render::CRenderContext&) {
    return false;
}
