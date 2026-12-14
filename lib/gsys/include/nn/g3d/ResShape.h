#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

/// Partial model of a g3d shape resource's data block. Only the fields used by gsys are declared.
struct ResShape {
    u8 _00[0x5e];
    u16 mMaterialIndex;  // 0x5e
    u8 _60[0x10];        // 0x60
};
KSYS_CHECK_SIZE_NX150(ResShape, 0x70);

}  // namespace nn::g3d
