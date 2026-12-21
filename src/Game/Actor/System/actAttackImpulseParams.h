#pragma once

#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class SensorAttackInfo;

/// Describes an attack impulse before it is applied to an actor. A DynamicActor's impulse
/// delegate may adjust @a mImpulse before the impulse is applied.
struct AttackImpulseParams {
    /* 0x00 */ sead::Vector3f mImpulse = sead::Vector3f::zero;
    /* 0x0c */ sead::Vector3f mPosition = sead::Vector3f::zero;
    /* 0x18 */ SensorAttackInfo* mSourceInfo{};
    /* 0x20 */ bool mIsPlayerAttacker{};
    /* 0x21 */ bool mAdjustDirection{};
};

}  // namespace uking::act
