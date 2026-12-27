#include "Game/Actor/Damage/actDamageMgrPlayer.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actImpulseBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {

void DamageMgrPlayer::resetDamage() {
    mOutOfWorldTimer = 0.0f;
    DamageMgr::resetDamage();
}

void DamageMgrPlayer::calcDamage() {
    if (auto* player = sead::DynamicCast<PlayerBase>(mActor)) {
        if (mOutOfWorldTimer > 0.0f) {
            if (!(player->mStateFlags & 0x80000000))
                ksys::Timer::update(&mOutOfWorldTimer, -1.0f);
            mWasOutOfWorldTimerActive = true;
        } else {
            mWasOutOfWorldTimerActive = false;
        }
    }
    DamageMgr::calcDamage();
}

s32 DamageMgrPlayer::getMaxImpulseDamage() {
    return 12;
}

bool DamageMgrPlayer::shouldIgnoreImpulseDamage(ksys::act::BaseProcLink* link) {
    // Check the current source on the actor rather than the link passed by the damage manager.
    ksys::act::ActorLinkConstDataAccess accessor;
    auto* impulse = mActor->getImpulseBaseProcLink();
    ksys::act::acquireActor(impulse ? &impulse->mLink : &ksys::act::getDummyBaseProcLink(),
                            &accessor);
    return accessor.isMagneGrabbed();
}

bool DamageMgrPlayer::isIceBreakableByAtk() {
    if (auto* player = sead::DynamicCast<PlayerBase>(mActor);
        player && (player->mPlayerFlags3 & 0x100))
        return false;
    return DamageMgr::isIceBreakableByAtk();
}

}  // namespace uking::act
