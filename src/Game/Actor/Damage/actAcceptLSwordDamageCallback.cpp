#include "Game/Actor/Damage/actAcceptLSwordDamageCallback.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

void AcceptLSwordDamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                      u32* reaction_type, u32* damage_type, u64 damage_info) {
    // Only attacks that deal damage (rather than, say, only an impulse) are accepted.
    if (*reaction_type != 1)
        return;

    const s32 damage_type_value = static_cast<s32>(*damage_type);
    if (damage_type_value != 5 && damage_type_value != 2)
        return;

    if (!mDamageManager)
        return;

    auto* as_list = mDamageManager->mActor->getASList();
    if (!as_list)
        return;

    if (as_list->invokeSequenceCallback(5, nullptr, 0, 0, &ksys::as::isEntryState, 0, true))
        *damage_type = 0xf;
}

}  // namespace uking::act
