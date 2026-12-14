#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

/// Rotation information for an actor that is being ridden, such as the player on a horse.
///
/// Only the parts used by already decompiled code are modelled; the remainder of the layout
/// has not been decompiled yet.
///
/// TODO: its first 0x38 bytes duplicate HorseRideInfo, from which this class should derive once
/// the two models are reconciled.
class FootRotationRideInfo {
    SEAD_RTTI_BASE(FootRotationRideInfo)
public:
    // TODO: name and split up the remaining members.
    u8 _8[0x10];                               // 0x08
    ksys::act::BaseProcLink mRiddenActorLink;  // 0x18
    u8 _28[0x8];                               // 0x28
    /// Ride state; the low two bits are both set while the actor is being ridden.
    u16 mRideState;         // 0x30
    u8 _32[0x2f0 - 0x32];   // 0x32
    sead::BitFlag8 mFlags;  // 0x2f0
};

}  // namespace uking::act
