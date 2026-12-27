#pragma once

#include <hyprland/src/render/decorations/IHyprWindowDecoration.hpp>

class CHyprdot : public IHyprWindowDecoration {
  public:
    static constexpr auto PASS_NAME = "CDotPassElement";

    using IHyprWindowDecoration::IHyprWindowDecoration;
    ~CHyprdot() override;

    SDecorationPositioningInfo getPositioningInfo() override;
    void                       onPositioningReply(const SDecorationPositioningReply&) override {}
    void                       draw(Render::CRenderContext& ctx, PHLMONITOR monitor, const float& alpha, const Render::SWindowRenderPresentation& presentation) override;
    void                       updateWindow(PHLWINDOW) override;
    void                       damageEntire() override;
    eDecorationLayer           getDecorationLayer() override;

    eDecorationType            getDecorationType() override {
        return DECORATION_CUSTOM;
    }
    uint64_t getDecorationFlags() override {
        return DECORATION_NON_SOLID;
    }
    std::string getDisplayName() override {
        return "Hyprdot";
    }

  private:
    CBox        m_bLastRelativeBox;
    SBoxExtents m_extents{};
};
