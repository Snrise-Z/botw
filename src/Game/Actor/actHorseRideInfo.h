#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Ride information owned by actors that can be ridden (horses, and NPCs with a horse).
class HorseRideInfo {
    SEAD_RTTI_BASE(HorseRideInfo)
public:
    virtual ~HorseRideInfo() = default;

    /// The actor this ride info belongs to.
    /* 0x08 */ ksys::act::Actor* mOwner = nullptr;
    /* 0x10 */ u64 mField_10 = 0;
    /* 0x18 */ ksys::act::BaseProcLink mRiderLink;
    /* 0x28 */ u64 mField_28 = 0;
    /* 0x30 */ u16 mField_30 = 0;
    /* 0x38 */ ksys::act::BaseProcLink mField_38;
};
KSYS_CHECK_SIZE_NX150(HorseRideInfo, 0x48);

}  // namespace uking::act
