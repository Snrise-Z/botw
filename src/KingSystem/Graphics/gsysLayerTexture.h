#pragma once

#include <basis/seadTypes.h>
#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <common/aglTextureData.h>
#include <common/aglTextureEnum.h>
#include <g3d/aglResTextureDataEx.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace agl {
class DrawContext;
}

namespace gsys {

/// A texture that a rendering layer is drawn into.
///
/// The real class lives in Nintendo's gsys library, which is not part of this repository, so only
/// the parts and members the decompiled callers need are declared here.
class LayerTexture : public sead::IDisposer {
public:
    LayerTexture();
    virtual ~LayerTexture();

    /// Resizes the layer's render buffer to the physical and virtual sizes.
    void setUp_(const sead::Vector2f& physical_size, const sead::Vector2f& virtual_size);
    /// Allocates a dynamic texture of the given physical size and sets the render buffer up for it.
    void allocDynamic_(const sead::Vector2f& physical_size, const sead::Vector2f& virtual_size,
                       bool arg, agl::TextureFormat format);
    /// Releases the dynamic texture and resets the texture data to the default one.
    void freeDynamic_();
    void bind_(agl::DrawContext* draw_context);

    /// The render buffer that draws into this layer texture.
    const agl::RenderBuffer& getRenderBuffer() const { return mRenderBuffer; }

protected:
    agl::RenderBuffer mRenderBuffer;              // 0x020
    agl::RenderTargetColor mRenderTargetColor;    // 0x088
    agl::TextureData* mDynamicTexture = nullptr;  // 0x200
    agl::g3d::ResTextureDataEx mResTextureData;   // 0x208
    agl::TextureData mTextureData;                // 0x3d0
};
KSYS_CHECK_SIZE_NX150(LayerTexture, 0x4f8);

// Defined here so that deriving classes, e.g. CopyLayerTexture, inline the base construction the
// same way the original does. The attribute keeps an out-of-line copy in the binary although every
// call is inlined, like the constructor the original emits (there it is the C1 variant; the two
// variants of a constructor without virtual bases are identical).
__attribute__((used)) inline LayerTexture::LayerTexture() {
    mRenderBuffer.setRenderTargetColor(0, &mRenderTargetColor);
}

}  // namespace gsys
