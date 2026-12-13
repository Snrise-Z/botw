#pragma once

#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

class LocationalLightDepthCube;

/// A point light placed in the world.
class PointLocationalLight : public LocationalLight {
    SEAD_RTTI_OVERRIDE(PointLocationalLight, LocationalLight)
public:
    PointLocationalLight();
    ~PointLocationalLight() override;

private:
    u32 _5c;                               // 0x5c
    agl::UniformBlock mUniformBlock;       // 0x60
    u32 mUboBufferSize;                    // 0xd8
    u8* mUboBuffer;                        // 0xe0
    u64 _e8;                               // 0xe8
    f32 _f0;                               // 0xf0
    f32 _f4;                               // 0xf4
    f32 _f8;                               // 0xf8
    f32 _fc;                               // 0xfc
    f32 _100;                              // 0x100
    f32 _104;                              // 0x104
    f32 _108;                              // 0x108
    f32 _10c;                              // 0x10c
    f32 _110;                              // 0x110
    f32 _114;                              // 0x114
    u64 _118;                              // 0x118
    LocationalLightDepthCube* mDepthCube;  // 0x120
    u32 _128;                              // 0x128
};
KSYS_CHECK_SIZE_NX150(PointLocationalLight, 0x130);

}  // namespace ksys::gfx
