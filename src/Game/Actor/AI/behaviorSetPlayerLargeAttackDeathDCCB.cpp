#include "Game/Actor/AI/behaviorSetPlayerLargeAttackDeathDCCB.h"

#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::behavior {

SetPlayerLargeAttackDeathDCCB::SetPlayerLargeAttackDeathDCCB(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetPlayerLargeAttackDeathDCCB::~SetPlayerLargeAttackDeathDCCB() = default;

bool SetPlayerLargeAttackDeathDCCB::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetPlayerLargeAttackDeathDCCB::enter() {
    SetDamageCallback::enter();
}

void SetPlayerLargeAttackDeathDCCB::calc() {
    SetDamageCallback::calc();
}

void SetPlayerLargeAttackDeathDCCB::leave() {
    SetDamageCallback::leave();
}

void SetPlayerLargeAttackDeathDCCB::loadParams() {
    SetDamageCallback::loadParams();
}

void SetPlayerLargeAttackDeathDCCB::DamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                                         u32* reaction_type, u32* damage_type,
                                                         u64 damage_info) {
    if (s32(*damage_type) < 15)
        return;

    auto* mgr = sead::DynamicCast<act::DamageMgr>(mDamageManager);
    if (!mgr)
        return;

    ksys::act::ActorLinkConstDataAccess attacker;
    ksys::act::acquireActor(mgr->getAttacker(), &attacker);
    if (act::PlayerBase::isSpinAttackActiveMaybe(attacker)) {
        *damage = 1;
        *damage_type = 30;
    }
}

ksys::act::DamageCallback* SetPlayerLargeAttackDeathDCCB::getDamageCallback() {
    return &mDamageCallback;
}

}  // namespace uking::behavior
