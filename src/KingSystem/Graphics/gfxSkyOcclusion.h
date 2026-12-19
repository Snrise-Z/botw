#pragma once

#include <basis/seadTypes.h>
#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// Renders the sky occlusion used to darken areas that are covered by the sky.
class SkyOcclusion : public sead::hostio::Node {
public:
    /// The render targets the sky occlusion is computed into.
    struct RenderTargets {
        RenderTargets();

        sead::BoundBox2f mBoxes[10];  // 0x00
        u8 _a0[0x10];                 // 0xa0
        s32 _b0 = 0;                  // 0xb0
        sead::BoundBox2f mBoxes2[5];  // 0xb4
        sead::BoundBox2f mBoxes3[6];  // 0x104
        u8 _164[0x14];                // 0x164

        agl::RenderBuffer mRenderBuffer;            // 0x178
        agl::RenderTargetColor mRenderTargetColor;  // 0x1e0
        agl::RenderTargetDepth mRenderTargetDepth;  // 0x358
        agl::TextureSampler mTextureSampler;        // 0x4d0
        u8 _640[8];                                 // 0x640
    };
    KSYS_CHECK_SIZE_NX150(RenderTargets, 0x648);

    SkyOcclusion();
    ~SkyOcclusion();

    /// Samples the terrain height around @a pos and writes it to @a height.
    /// The body (0x7100f29eb4) has not been decompiled yet; only its signature is known.
    void getHeight(f32* height, const sead::Vector2f& pos);

private:
    u32 _08;                           // 0x08
    void* _10;                         // 0x10
    agl::TextureSampler mSamplers[5];  // 0x18
    u8 _748[0x88];                     // 0x748
    RenderTargets mRenderTargets;      // 0x7d0
    u8 _e18[0x30];                     // 0xe18

public:
    /// Flags of the sky occlusion renderer. Bit 1 is set while the current stage uses sky
    /// occlusion; bit 31 is set while a stage is being loaded or reset, and when the monster
    /// shop NPC is pre-deleted.
    u32 mFlags;  // 0xe48

private:
    u8 _e4c[4];  // 0xe4c
};
KSYS_CHECK_SIZE_NX150(SkyOcclusion, 0xe50);

}  // namespace ksys::gfx
