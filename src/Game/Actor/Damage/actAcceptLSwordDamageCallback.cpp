#include "Game/Actor/Damage/actAcceptLSwordDamageCallback.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

void AcceptLSwordDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    // Only attacks that deal damage (rather than, say, only an impulse) are accepted.
    if (*a4 != 1)
        return;

    const s32 reaction_type = static_cast<s32>(*a5);
    if (reaction_type != 5 && reaction_type != 2)
        return;

    if (!mDamageManager)
        return;

    auto* as_list = mDamageManager->mActor->getASList();
    if (!as_list)
        return;

    if (as_list->invokeSequenceCallback(5, nullptr, 0, 0, &ksys::as::isEntryState, 0, true))
        *a5 = 0xf;
}

}  // namespace uking::act
