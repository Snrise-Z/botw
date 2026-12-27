#include "Game/Actor/AI/behaviorBossBgm.h"

#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

BossBgm::BossBgm(const InitArg& arg) : Behavior(arg) {}

BossBgm::~BossBgm() = default;

bool BossBgm::init_(sead::Heap*) {
    return true;
}

static u32 getBossBgmId(s32 boss_type) {
    switch (boss_type) {
    case 0:
        return 2;
    case 1:
        return 1;
    case 2:
        return 3;
    case 3:
        return 5;
    case 4:
        return 4;
    default:
        return 0;
    }
}

// NON_MATCHING: The actor is loaded after the type lookup, and the local ID uses a different
// stack slot. The mapping and the default ID passed to registerActor are identical.
void BossBgm::enter() {
    auto& mgr = act::DamageInfoMgr::instance()->getBossBgmMgr();
    const u32 bgm_id = getBossBgmId(*mBossType);
    mgr.registerActor(mActor, &bgm_id);
}

void BossBgm::calc() {}

void BossBgm::leave() {
    act::DamageInfoMgr::instance()->getBossBgmMgr().unregisterActor(mActor);
}

void BossBgm::loadParams() {
    getS32(&mBossType, "BossType");
}

}  // namespace uking::behavior
