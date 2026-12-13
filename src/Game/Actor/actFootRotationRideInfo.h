#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace uking::act {

/// Rotation information for an actor that is being ridden, such as the player on a horse.
///
/// Only the parts used by already decompiled code are modelled; the remainder of the layout
/// has not been decompiled yet.
class FootRotationRideInfo {
    SEAD_RTTI_BASE(FootRotationRideInfo)
public:
    // TODO: name and split up the remaining members.
    u8 _8[0x2e8];           // 0x8
    sead::BitFlag8 mFlags;  // 0x2f0
};

}  // namespace uking::act
