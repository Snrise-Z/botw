#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// One of the enemy HP gauges that the 3D main screen draws; the screen sorts these by distance.
struct EnemyHpGauge {
    sead::Vector3f mPos;  // 0x00
    /// The enemy's current life; drives the gauge's fill.
    u32 mCurrentLife = 0;  // 0x0c
    /// The enemy's maximum life; the gauge is drawn relative to it.
    u32 mMaxLife = 0;   // 0x10
    s32 mId = -1;       // 0x14
    f32 mDistance = 0;  // 0x18
    u8 mFlag1c = 0;     // 0x1c
    u8 mFlag1d = 0;     // 0x1d
    u8 mFlag1e = 0;     // 0x1e
    u8 mFlag1f = 0;     // 0x1f
    u8 mFlag20 = 0;     // 0x20
};
KSYS_CHECK_SIZE_NX150(EnemyHpGauge, 0x24);

}  // namespace uking::ui
