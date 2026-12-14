#pragma once

#include <basis/seadTypes.h>
#include <common/aglGPUMemAddr.h>
#include <gfx/seadViewport.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>

#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/gsysLayer.h"
#include "KingSystem/Graphics/gsysLayerTexture.h"
#include "KingSystem/Utils/Types.h"

namespace agl {
class DrawContext;
class RenderBuffer;
}  // namespace agl

namespace sead {
class Heap;
}

namespace gsys {

/// A render target texture whose contents are copied from a rendering layer.
class CopyLayerTexture : public LayerTexture, public sead::hostio::Node {
public:
    enum class Format {
        R8_G8_B8_A8 = 0,
        R10_G10_B10_A2 = 1,
        BC1 = 2,
        BC3 = 3,
    };

    /// The point in a layer's rendering step at which the copy is performed.
    enum class CopyTiming {
        PreDraw = 0,
        PostDraw = 1,
    };

    CopyLayerTexture();
    ~CopyLayerTexture() override;

    void initialize(u32 width, u32 height, Format format, sead::Heap* heap);
    void setLayer(Layer* layer);
    void adjustTrimViewportToLayer();
    bool copy(agl::DrawContext* draw_context, CopyTiming timing,
              const agl::RenderBuffer& render_buffer, const sead::Viewport& viewport);

private:
    Layer* mLayer = nullptr;  // 0x500
    /// The timing the copy was last requested for, or -1 if no copy is pending.
    s8 mCopyTiming = -1;  // 0x508
    /// Whether the texture should be converted back to sRGB after the copy.
    bool mRestoreSrgb = false;                     // 0x509
    agl::GPUMemAddrBase mGPUMemAddr;               // 0x510
    agl::TextureSampler mTextureSampler;           // 0x528
    sead::Viewport mTrimViewport;                  // 0x698
    agl::utl::DebugTexturePage mDebugTexturePage;  // 0x6c0
};
KSYS_CHECK_SIZE_NX150(CopyLayerTexture, 0x900);

}  // namespace gsys
