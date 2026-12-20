#include "Game/Actor/AI/aiAssassinBossRoot.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

namespace {

/// Returns the actor's current life, or 1 if the actor has no life value.
s32 getLifeOrOne(ksys::act::Actor* actor) {
    if (s32* life = actor->getLife())
        return *life;
    return 1;
}

}  // namespace

AssassinBossRoot::AssassinBossRoot(const InitArg& arg) : AssassinBossRootBase(arg) {}

AssassinBossRoot::~AssassinBossRoot() = default;

bool AssassinBossRoot::init_(sead::Heap* heap) {
    return AssassinBossRootBase::init_(heap);
}

void AssassinBossRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    AssassinBossRootBase::enter_(params);
}

void AssassinBossRoot::leave_() {
    AssassinBossRootBase::leave_();
}

void AssassinBossRoot::loadParams_() {
    AssassinBossRootBase::loadParams_();
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mBattleAvoidNum_s, "BattleAvoidNum");
}

void AssassinBossRoot::DamageCallbackD::call(u32* damage, s32* impulse, u32* min_damage,
                                             u32* reaction_type, u32* damage_type,
                                             u64 damage_info) {
    if (static_cast<s32>(*damage) < 1)
        return;

    auto* damage_mgr = sead::DynamicCast<uking::act::DamageManagerBase>(mDamageManager);
    if (!damage_mgr)
        return;

    if (damage_mgr->checkDamageFlags(1))
        return;

    // Do not let the damage reduce the boss's life to zero.
    if (static_cast<s32>(*damage) < getLifeOrOne(damage_mgr->mActor))
        return;

    *damage = static_cast<u32>(getLifeOrOne(damage_mgr->mActor) - 1);
}

}  // namespace uking::ai
