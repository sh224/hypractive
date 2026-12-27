#pragma once

#include <hyprland/src/render/decorations/IHyprWindowDecoration.hpp>
#include "rules.hpp"

class CHyprdot : public IHyprWindowDecoration {
  public:
    static constexpr auto PASS_NAME = "CDotPassElement";

    explicit CHyprdot(const PHLWINDOW& window);
    ~CHyprdot() override;

    void                       updateRules(const PHLWINDOW& window);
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
    bool         shouldDecorate(const PHLWINDOW& window) const;
    bool         shouldDraw(const PHLWINDOW& window) const;
    CBox         dotBox(const PHLWINDOW& window) const;
    CBox         presentedDotBox(const PHLWINDOW& window, const Render::SWindowRenderPresentation& presentation) const;

    SDotSettings m_settings;
    CBox         m_lastLogicalBox;
    SBoxExtents  m_extents{};
};
