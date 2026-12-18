#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A removable part of a horse (reins, mane/rope or saddle) that another actor can hold.
class HorseReins : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(HorseReins, ksys::act::Actor)
public:
    /// Link to the horse this part belongs to.
    // 0x840
    ksys::act::BaseProcLink mHorseLink;
    /// Link to the actor that is currently holding this part.
    // 0x850
    ksys::act::BaseProcLink mAttachedActorLink;
    // 0x860: fields that have not been decompiled yet.
    u8 _860[0x8];
    /// Flags set while an actor grabs or holds this part.
    // 0x868
    sead::BitFlag8 mFlags;
};
KSYS_CHECK_SIZE_NX150(HorseReins, 0x870);

}  // namespace uking::act
