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

/// Returns the horse that the equipment actor @a horse_reins belongs to, or null if there is none.
/// (0x7100e7ba64)
ksys::act::Actor* getEquipmentOwnerHorseMaybe(HorseReins* horse_reins);
/// Links @a horse_reins to @a horse, or releases the link if @a horse is null. (0x7100e7bc10)
void setEquipmentOwnerHorseMaybe(HorseReins* horse_reins, ksys::act::Actor* horse);

}  // namespace uking::act
