#include "Game/Actor/Damage/actWeaponLinkTimers.h"

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/System/Timer.h"

namespace uking {

namespace {

/// Updates the timers of the weapon links in @a timers.
KSYS_ALWAYS_INLINE void updateTimers(sead::SafeArray<WeaponLinkTimer, 16>& timers) {
    for (auto& entry : timers) {
        if (!entry.mLink.hasProcInCalcState()) {
            entry.mLink.reset();
            continue;
        }

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&entry.mLink, &accessor);
        if (!uking::act::Weapon::hasParentActor(accessor) && entry.mTimer > 0.0f)
            ksys::Timer::update(&entry.mTimer, -1.0f);
        else
            entry.mLink.reset();
    }
}

}  // namespace

void updateWeaponLinkTimers(WeaponLinkTimers* timers) {
    updateTimers(timers->mTimers[0]);
    updateTimers(timers->mTimers[1]);
}

}  // namespace uking
