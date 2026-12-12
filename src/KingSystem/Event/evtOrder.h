#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::evt {

/// A single recorded frame of the event patroller.
struct Order {
    sead::Vector3f cameraPos;                    // 0x00
    sead::Vector3f cameraAt;                     // 0x0c
    sead::Vector3f playerPos;                    // 0x18
    sead::Vector3f playerDir;                    // 0x24
    sead::Vector3f terrainCenter;                // 0x30
    s32 terrainLevel;                            // 0x3c
    f32 cameraFov;                               // 0x40
    sead::Vector3f specialActorPos;              // 0x44
    sead::Vector3f specialActorDir;              // 0x50
    u32 _5c;                                     // 0x5c
    sead::FixedSafeString<64> specialActorName;  // 0x60
};
KSYS_CHECK_SIZE_NX150(Order, 0xb8);

}  // namespace ksys::evt
