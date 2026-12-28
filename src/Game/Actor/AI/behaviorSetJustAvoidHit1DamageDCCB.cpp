#include "Game/Actor/AI/behaviorSetJustAvoidHit1DamageDCCB.h"

#include "Game/Actor/actEnemy.h"

namespace uking::behavior {

SetJustAvoidHit1DamageDCCB::SetJustAvoidHit1DamageDCCB(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetJustAvoidHit1DamageDCCB::~SetJustAvoidHit1DamageDCCB() = default;

bool SetJustAvoidHit1DamageDCCB::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetJustAvoidHit1DamageDCCB::enter() {
    SetDamageCallback::enter();
}

void SetJustAvoidHit1DamageDCCB::calc() {
    SetDamageCallback::calc();
}

void SetJustAvoidHit1DamageDCCB::leave() {
    SetDamageCallback::leave();
}

void SetJustAvoidHit1DamageDCCB::loadParams() {
    SetDamageCallback::loadParams();
}

void SetJustAvoidHit1DamageDCCB::DamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                                      u32* reaction_type, u32* damage_type,
                                                      u64 damage_info) {
    if (s32(*damage_type) < 15)
        return;

    const auto* enemy = sead::DynamicCast<act::Enemy>(mDamageManager->mActor);
    if (enemy && enemy->mInterestTargetFlags.isOnBit(0))
        *damage = 1;
}

ksys::act::DamageCallback* SetJustAvoidHit1DamageDCCB::getDamageCallback() {
    return &mDamageCallback;
}

}  // namespace uking::behavior
