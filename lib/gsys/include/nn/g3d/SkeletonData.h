#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

/// Partial view of a g3d skeleton resource's data block, as laid out by BotW 1.5.0. The SDK's
/// nn::g3d::ResSkeletonData declares extra fields before the bone count, so gsys uses this view.
struct SkeletonData {
    u8 _00[0x3c];
    u16 mBoneCount;  // 0x3c
    u8 _3e[0x2];     // 0x3e
};
KSYS_CHECK_SIZE_NX150(SkeletonData, 0x40);

}  // namespace nn::g3d
