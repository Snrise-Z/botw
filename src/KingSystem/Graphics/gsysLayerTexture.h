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

    void setUp_(const sead::Vector2f& virtual_size, const sead::Vector2f& physical_area);
    void allocDynamic_(const sead::Vector2f& virtual_size, const sead::Vector2f& physical_area,
                       bool arg, agl::TextureFormat format);
    void freeDynamic_();
    void bind_(agl::DrawContext* draw_context);

protected:
    agl::RenderBuffer mRenderBuffer;              // 0x020
    agl::RenderTargetColor mRenderTargetColor;    // 0x088
    agl::TextureData* mDynamicTexture = nullptr;  // 0x200
    agl::g3d::ResTextureDataEx mResTextureData;   // 0x208
    agl::TextureData mTextureData;                // 0x3d0
};
KSYS_CHECK_SIZE_NX150(LayerTexture, 0x4f8);

inline LayerTexture::LayerTexture() {
    mRenderBuffer.setRenderTargetColor(0, &mRenderTargetColor);
}

}  // namespace gsys
