#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// One instance of an actor inside a cluster resource.
struct ClusterFileInstance {
    sead::Vector3f mPosition;  // 0x00
    sead::Vector3f mRotation;  // 0x0c
    f32 mScale;                // 0x18
    f32 _1c;                   // 0x1c
};
KSYS_CHECK_SIZE_NX150(ClusterFileInstance, 0x20);

}  // namespace ksys::act
