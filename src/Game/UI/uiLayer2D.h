#pragma once

#include "KingSystem/Graphics/aglDrawMethod.h"
#include "KingSystem/Graphics/gsysLayer.h"

namespace uking::ui {

/// The UI layer shares its draw method between the layout and debug render steps.
class Layer2D : public gsys::Layer {
    SEAD_RTTI_OVERRIDE(Layer2D, gsys::Layer)

public:
    enum RenderStep : s32 {
        RenderStep_Layout,
        RenderStep_Debug,
        RenderStep_Num,
    };

    Layer2D();
    ~Layer2D() override;

    s32 getRenderStepNum() const override;
    sead::SafeString getRenderStepName(s32 index) const override;
    void doInitialize(sead::Heap* heap) override;

private:
    virtual void draw_(const agl::lyr::RenderInfo& info) const;

    agl::lyr::DrawMethod mDrawMethod;  // 0xe88
};
KSYS_CHECK_SIZE_NX150(Layer2D, 0xee8);

}  // namespace uking::ui
