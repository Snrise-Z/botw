#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The raw enemy gauge data the screen collects for the 3D enemy HP gauges.
struct EnemyHpGaugeData {
    sead::Vector3f mPos = sead::Vector3f::zero;  // 0x00
    u32 _0c = 0;                                 // 0x0c
    u32 _10 = 0;                                 // 0x10
    s32 mId = -1;                                // 0x14
    u8 mFlag18 = 0;                              // 0x18
    u8 mFlag19 = 0;                              // 0x19
    u8 mFlag1a = 0;                              // 0x1a
    u8 mFlag1b = 0;                              // 0x1b
};
KSYS_CHECK_SIZE_NX150(EnemyHpGaugeData, 0x1c);

}  // namespace uking::ui
