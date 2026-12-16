#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace gsys {

/// A game rendering layer.
///
/// The real class lives in Nintendo's gsys library, which is not part of this repository, so it is
/// declared here with just the interface and layout the decompiled callers need.
class Layer : public agl::lyr::Layer {
public:
    Layer();
    virtual ~Layer();

    SEAD_RTTI_OVERRIDE(Layer, agl::lyr::Layer)

    void initializeImpl(sead::Heap* heap) override;
    void calcImpl() override;
    void postCalcCommandImpl() override;
    void preDrawImpl(const agl::lyr::RenderInfo& info) const override;
    void preDrawRenderStepImpl(const agl::lyr::RenderInfo& info) const override;
    void preDrawRenderStepMethodImpl(const agl::lyr::RenderInfo& info,
                                     const agl::lyr::DrawMethod& method) const override;
    void postDrawRenderStepMethodImpl(const agl::lyr::RenderInfo& info,
                                      const agl::lyr::DrawMethod& method) const override;
    void postDrawRenderStepImpl(const agl::lyr::RenderInfo& info) const override;
    void postDrawImpl(const agl::lyr::RenderInfo& info) const override;
    bool isForceInvisible() const override;
    void calcJobWeight() override;

    virtual void doInitialize(sead::Heap* heap);
    virtual void doCalc();
    virtual void doPreDraw(const agl::lyr::RenderInfo& info) const;
    virtual void doPostDraw(const agl::lyr::RenderInfo& info) const;
};
KSYS_CHECK_SIZE_NX150(Layer, 0xe88);

}  // namespace gsys
