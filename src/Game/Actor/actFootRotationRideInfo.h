#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Rotation information for an actor that is being ridden, such as the player on a horse.
///
/// Only the parts used by already decompiled code are modelled; the remainder of the layout
/// has not been decompiled yet.
class FootRotationRideInfo {
    SEAD_RTTI_BASE(FootRotationRideInfo)
public:
    u8 _8[0x10];  // 0x8
    /// Link to the actor that is being ridden (or that this actor is attached to).
    ksys::act::BaseProcLink mLink;  // 0x18
    u8 _28[0x2f0 - 0x28];           // 0x28
    sead::BitFlag8 mFlags;          // 0x2f0
};

}  // namespace uking::act
