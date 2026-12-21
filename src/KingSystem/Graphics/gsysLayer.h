#pragma once

#include <basis/seadTypes.h>
#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <gfx/seadColor.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/gsysLayerTexture.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl {
class TextureData;
}

namespace agl::utl {
class MultiFilter;
}

namespace gsys {

class CopyLayerTexture;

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

    /// Whether the layer renders into its own texture.
    s32 mHasOwnTexture;  // 0x208

    // 0x20c: not decompiled yet.
    u8 _20c[4];  // 0x20c

    /// The filter applied to the layer's texture.
    agl::utl::MultiFilter* mMultiFilter;  // 0x210

    // 0x218: not decompiled yet.
    void* mField218;  // 0x218

    /// The layer whose texture this layer displays, if any.
    Layer* mTextureSourceLayer;  // 0x220

    /// The texture coordinate passed to the layer's texture filters.
    sead::Vector2f mFilterTexCoord;  // 0x228

    /// A texture that is drawn on top of the layer.
    agl::TextureData* mOverlayTexture;  // 0x230

    /// The sampler for mOverlayTexture.
    agl::TextureSampler mOverlayTextureSampler;  // 0x238

    // 0x3a8: not decompiled yet.
    u8 _3a8[8];  // 0x3a8

    /// The name used when the layer is registered with the debug texture page.
    sead::FixedSafeString<32> mDebugName;  // 0x3b0

    /// The copy layer texture that is currently attached to this layer, if any.
    gsys::CopyLayerTexture* mCopyLayerTexture;  // 0x3e8

    /// The layer texture that this layer renders into.
    gsys::LayerTexture mLayerTexture;  // 0x3f0

    /// The render buffer that draws into the layer texture.
    agl::RenderBuffer mRenderBuffer;  // 0x8e8

    union {
        /// The render target color that the layer renders into.
        agl::RenderTargetColor mRenderTargetColor;  // 0x950

        struct {
            u8 _950[0xa00 - 0x950];
            /// The bounds that the layer is rendered into. In the original binary this field
            /// overlaps the render target color's texture data.
            sead::BoundBox2f* mScreenArea;  // 0xa00
            u8 _a08[0xac8 - 0xa08];
        };
    };

    /// The texture that holds the layer's rendered frame, if any.
    agl::TextureData* mDynamicTexture;  // 0xac8

    /// The sampler for mDynamicTexture.
    agl::TextureSampler mDynamicTextureSampler;  // 0xad0

    /// The texture allocator use size that was observed when the layer was last drawn.
    s32 mLastTextureUseSize;  // 0xc40

    /// Rendering flags; bit 1 forces the layer to be invisible and bit 5 is checked before
    /// clearing the shader context.
    u16 mRenderFlags;  // 0xc44

    // 0xc46: not decompiled yet.
    u8 _c46[0xc48 - 0xc46];  // 0xc46

    /// The debug texture page that the layer's texture is registered with.
    agl::utl::DebugTexturePage mDebugTexturePage;  // 0xc48
};

KSYS_CHECK_SIZE_NX150(Layer, 0xe88);

}  // namespace gsys
