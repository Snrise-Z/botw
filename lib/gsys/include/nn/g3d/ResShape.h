#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

class ResMesh;

/// Partial model of a g3d shape resource's data block. Only the fields used by gsys are declared.
struct ResShape {
    u8 _00[0x20];        // 0x00
    ResMesh* mResMesh;   // 0x20
    u8 _28[0x28];        // 0x28
    void* mEx;           // 0x50: the gsys extension attached to this shape
    u8 _58[0x6];         // 0x58
    u16 mMaterialIndex;  // 0x5e
    u8 _60[0x7];         // 0x60
    /// The lod level the sub mesh ranges of the shape are sized for.
    u8 mLod;      // 0x67
    u8 _68[0x8];  // 0x68
};
KSYS_CHECK_SIZE_NX150(ResShape, 0x70);

}  // namespace nn::g3d
