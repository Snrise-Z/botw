#include "Game/Actor/Action/actionRemainsElectricWeakPointWaitDamageCallback.h"

#include <prim/seadSafeString.h>

#include "Game/Actor/System/actSensorAttackInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

// NON_MATCHING: clang schedules the game data flag lookup ahead of building its key string and
// materialises the string literal's address differently. The values read and written are identical.
void RemainsElectricWeakPointWaitDamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                                      u32* reaction_type, u32* damage_type,
                                                      u64 damage_info) {
    if (static_cast<s32>(*damage) < 1)
        return;

    if (*reaction_type != 4) {
        *damage = 0;
        *reaction_type = -1;
        *damage_type = -1;
        return;
    }

    if (auto* mgr = ksys::gdt::Manager::instance()) {
        auto& param = mgr->getParam();
        bool is_battle = false;
        param.get().getBuffer()->getBool(&is_battle, "Electric_Relic_Battle",
                                         param.shouldCheckPermissions(), true);
        if (!is_battle) {
            *damage = 0;
            *impulse = 0;
            *min_damage = 0;
            *reaction_type = -1;
            *damage_type = -1;
            return;
        }
    }

    ksys::act::Actor* actor = mDamageManager->mActor;
    if (!actor)
        return;

    if (s32* life = actor->getLife(); life && *life <= 0) {
        *damage = 0;
        *reaction_type = -1;
        *damage_type = -1;
        return;
    }

    auto* info = uking::act::getSensorAttackInfo(actor, 0);
    if (!info)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->mDamageSourceLink, &accessor);

    const sead::SafeString& name = accessor.getName();
    if (name == "BombArrow_A") {
        *damage = 1;
        *impulse = 0;
        *min_damage = 0;
    } else {
        *damage = 0;
        *impulse = 0;
        *min_damage = 0;
        *reaction_type = -1;
        *damage_type = -1;
    }
}

}  // namespace uking::action
