#pragma once

#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// A line light placed in the world.
class LineLocationalLight : public LocationalLight {
    SEAD_RTTI_OVERRIDE(LineLocationalLight, LocationalLight)
public:
    LineLocationalLight();
    ~LineLocationalLight() override;

private:
    u32 _5c = 0;                      // 0x5c
    agl::UniformBlock mUniformBlock;  // 0x60
    // Pairs of f32 parameters; the original stores each pair as one 64-bit word.
    u64 _d8 = 0;                       // 0xd8
    u64 _e0 = 0;                       // 0xe0
    u64 _e8 = 0;                       // 0xe8
    u64 _f0 = 0x0000000040a00000ull;   // 0xf0
    u64 _f8 = 0x3f80000000000000ull;   // 0xf8
    u64 _100 = 0x3e99999a00000000ull;  // 0x100
    u64 _108 = 0x3f80000000000000ull;  // 0x108
    u64 _110 = 0x000000003f800000ull;  // 0x110
    u32 _118 = 0;                      // 0x118
};
KSYS_CHECK_SIZE_NX150(LineLocationalLight, 0x120);

}  // namespace ksys::gfx
