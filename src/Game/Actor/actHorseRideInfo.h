#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Ride information owned by actors that can be ridden (horses, and NPCs with a horse).
/// Only the members used by already decompiled code are modelled; the class's methods
/// (0x7100e7bec0, ...) have not been decompiled yet.
/// TODO: the layout duplicates the first 0x38 bytes of FootRotationRideInfo (the base of
/// Player::RideInfo), which should eventually derive from this class. Until then, keep the two
/// models in sync.
class HorseRideInfo {
    SEAD_RTTI_BASE(HorseRideInfo)
public:
    explicit HorseRideInfo(ksys::act::Actor* owner) : mOwner(owner) {}
    virtual ~HorseRideInfo() = default;

    /// The actor this ride info belongs to.
    /* 0x08 */ ksys::act::Actor* mOwner;
    /* 0x10 */ u64 mField_10 = 0;
    /* 0x18 */ ksys::act::BaseProcLink mRiderLink;
    /* 0x28 */ u64 mField_28 = 0;
    /* 0x30 */ u16 mField_30 = 0;
};
KSYS_CHECK_SIZE_NX150(HorseRideInfo, 0x38);

}  // namespace uking::act
