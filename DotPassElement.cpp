#include "DotPassElement.hpp"
#include <hyprland/src/render/OpenGL.hpp>
#include <hyprland/src/render/Renderer.hpp>
#include "dotDeco.hpp"

using namespace Render::GL;

CDotPassElement::CDotPassElement(const CDotPassElement::SDotData& data_) : data(data_) {
    ;
}

std::vector<UP<IPassElement>> CDotPassElement::draw() {
    data.deco->drawPass(g_pHyprRenderer->m_renderData.pMonitor.lock(), data.a);
    return {};
}

bool CDotPassElement::needsLiveBlur() {
    return false;
}

bool CDotPassElement::needsPrecomputeBlur() {
    return false;
}
