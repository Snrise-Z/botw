#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

namespace agl::sdw {

/// The shadow map textures of one depth shadow.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the members and interface the decompiled callers need.
class ShadowMap {
public:
    ShadowMap();

    /// Releases the half resolution shadow map buffers.
    void freeHalf() const;

    /// Sets the shadow map resolution; the sizes are rounded up to a multiple of eight.
    void setSize(const sead::Vector2i& size);

private:
    u8 _00[0x50];

public:
    /// The shadow map style: 1 draws the variance shadow map, 0 the depth shadow map.
    u32 mType;  // 0x50

private:
    u8 _54[0xf0 - 0x54];

public:
    /// Mirrors the scene config's "force array" flag; it selects the allocator used for the depth
    /// buffer.
    bool mForceArray;  // 0xf0

private:
    u8 _f1[0x110 - 0xf1];

public:
    /// Selects the depth buffer format and allocation type that the shadow map uses.
    bool mEnableHiZ;  // 0x110

private:
    u8 _111[0x1d0 - 0x111];

public:
    /// Whether a half resolution shadow map is created; mHalfSampler is only valid when it is.
    bool mCreateHalf;  // 0x1d0

private:
    u8 _1d1[0x580 - 0x1d1];

public:
    /// The sampler of the half resolution shadow map.
    agl::TextureSampler mHalfSampler;  // 0x580

private:
    u8 _6f0[0x10f0 - 0x6f0];
};
KSYS_CHECK_SIZE_NX150(ShadowMap, 0x10f0);

}  // namespace agl::sdw
