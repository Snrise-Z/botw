#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

/// Partial model of a g3d material resource's data block. The block is 0xb8 bytes; the material
/// object stores a back reference to its gsys extension at 0x88.
struct ResMaterialData {
    u8 _00[0x88];
    void* mEx;  // 0x88
    u8 _90[0x28];
};
KSYS_CHECK_SIZE_NX150(ResMaterialData, 0xb8);

}  // namespace nn::g3d
