#include "Game/Actor/Action/actionRemainsElectricWeakPointWaitDamageCallback.h"

#include <prim/seadSafeString.h>

#include "Game/Actor/System/actSensorAttackInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

// NON_MATCHING: clang schedules the game data flag lookup ahead of building its key string and
// materialises the string literal's address differently. The values read and written are identical.
void RemainsElectricWeakPointWaitDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                                      u64 a6) {
    if (static_cast<s32>(*a1) < 1)
        return;

    if (*a4 != 4) {
        *a1 = 0;
        *a4 = -1;
        *a5 = -1;
        return;
    }

    if (auto* mgr = ksys::gdt::Manager::instance()) {
        auto& param = mgr->getParam();
        bool is_battle = false;
        param.get().getBuffer()->getBool(&is_battle, "Electric_Relic_Battle",
                                         param.shouldCheckPermissions(), true);
        if (!is_battle) {
            *a1 = 0;
            *a2 = 0;
            *a3 = 0;
            *a4 = -1;
            *a5 = -1;
            return;
        }
    }

    ksys::act::Actor* actor = mDamageManager->mActor;
    if (!actor)
        return;

    if (s32* life = actor->getLife(); life && *life <= 0) {
        *a1 = 0;
        *a4 = -1;
        *a5 = -1;
        return;
    }

    auto* info = uking::act::getSensorAttackInfo(actor, 0);
    if (!info)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->mDamageSourceLink, &accessor);

    const sead::SafeString& name = accessor.getName();
    if (name == "BombArrow_A") {
        *a1 = 1;
        *a2 = 0;
        *a3 = 0;
    } else {
        *a1 = 0;
        *a2 = 0;
        *a3 = 0;
        *a4 = -1;
        *a5 = -1;
    }
}

}  // namespace uking::action
