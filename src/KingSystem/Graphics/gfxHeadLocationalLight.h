#pragma once

#include <cmath>
#include <math/seadVector.h>
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// The locational light that follows the player's head.
class HeadLocationalLight : public LocationalLight {
    SEAD_RTTI_OVERRIDE(HeadLocationalLight, LocationalLight)
public:
    HeadLocationalLight();
    ~HeadLocationalLight() override;

private:
    u32 _5c = 0;                      // 0x5c
    agl::UniformBlock mUniformBlock;  // 0x60
    // Pairs of f32 parameters; the original stores each pair as one 64-bit word.
    u64 _d8 = 0;                       // 0xd8
    u64 _e0 = 0x3f80000000000000ull;   // 0xe0
    u64 _e8 = 0;                       // 0xe8
    u64 _f0 = 0x0000000040a00000ull;   // 0xf0
    u64 _f8 = 0x3f80000000000000ull;   // 0xf8
    u64 _100 = 0x3f80000041200000ull;  // 0x100
    u64 _108 = 0x3ee666663dcccccdull;  // 0x108
    u64 _110 = 0x3f8000003f000000ull;  // 0x110
    u64 _118 = 0x3dcccccd00000000ull;  // 0x118
    u64 _120 = 0x40a0000040a00000ull;  // 0x120
    u64 _128 = 0x3f8000003f800000ull;  // 0x128
};
KSYS_CHECK_SIZE_NX150(HeadLocationalLight, 0x130);

}  // namespace ksys::gfx
