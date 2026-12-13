#pragma once

#include <cmath>
#include <math/seadVector.h>
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// The locational light that marks a dungeon's goal.
class DgnGoalLocationalLight : public LocationalLight {
    SEAD_RTTI_OVERRIDE(DgnGoalLocationalLight, LocationalLight)
public:
    DgnGoalLocationalLight();
    ~DgnGoalLocationalLight() override;

private:
    u32 _5c = 0;                                // 0x5c
    agl::UniformBlock mUniformBlock;            // 0x60
    u64 _d8 = 0;                                // 0xd8
    u32 _e0 = 0;                                // 0xe0
    sead::Vector3f _e4 = sead::Vector3f::zero;  // 0xe4
    // Pairs of f32 parameters; the original stores each pair as one 64-bit word.
    u64 _f0 = 0x0000000040a00000ull;   // 0xf0
    u64 _f8 = 0x3f80000000000000ull;   // 0xf8
    u64 _100 = 0x4000000000000000ull;  // 0x100
    u64 _108 = 0x4000000040000000ull;  // 0x108
    u64 _110 = 0x7fc000007fc00000ull;  // 0x110
    u64 _118 = 0x7fc000007fc00000ull;  // 0x118
    u64 _120 = 0x7fc000007fc00000ull;  // 0x120
    u64 _128 = 0x7fc000007fc00000ull;  // 0x128
    u64 _130 = 0x7fc000007fc00000ull;  // 0x130
    u64 _138 = 0x7fc000007fc00000ull;  // 0x138
    u64 _140 = 0x408000003f800000ull;  // 0x140
    u64 _148 = 0x4080000040800000ull;  // 0x148
    u64 _150 = 0;                      // 0x150
    u8 _158[0x30];                     // 0x158
};
KSYS_CHECK_SIZE_NX150(DgnGoalLocationalLight, 0x188);

}  // namespace ksys::gfx
