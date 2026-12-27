#pragma once
#include <hyprland/src/render/pass/PassElement.hpp>

class CHyprdot;

class CDotPassElement : public IPassElement {
  public:
    struct SDotData {
        CHyprdot* deco = nullptr;
        float     a    = 1.F;
    };

    CDotPassElement(const SDotData& data_);
    virtual ~CDotPassElement() = default;

    virtual std::vector<UP<IPassElement>> draw(Render::CRenderContext& ctx) override;
    virtual bool                          needsLiveBlur(Render::CRenderContext&) override;
    virtual bool                          needsPrecomputeBlur(Render::CRenderContext&) override;

    virtual const char*                   passName() override {
        return "CDotPassElement";
    }

    virtual ePassElementType type() override {
        return EK_CUSTOM;
    }

  private:
    SDotData data;
};
