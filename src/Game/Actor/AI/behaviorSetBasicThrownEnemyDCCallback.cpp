#include "Game/Actor/AI/behaviorSetBasicThrownEnemyDCCallback.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::behavior {

SetBasicThrownEnemyDCCallback::SetBasicThrownEnemyDCCallback(const InitArg& arg) : Behavior(arg) {}

SetBasicThrownEnemyDCCallback::~SetBasicThrownEnemyDCCallback() = default;

bool SetBasicThrownEnemyDCCallback::init_(sead::Heap* heap) {
    return true;
}

void SetBasicThrownEnemyDCCallback::enter() {
    ai::addDamageCallback(mActor, 4, &mDefenselessCallback);
    ai::addDamageCallback(mActor, 1, &mAttackStateChangeCallback);
    ai::addDamageCallback(mActor, 3, &mFallDamageCallback);
}

void SetBasicThrownEnemyDCCallback::calc() {}

void SetBasicThrownEnemyDCCallback::leave() {
    ai::removeDamageCallbackTiming(mActor, &mDefenselessCallback);
    ai::removeDamageCallbackTiming(mActor, &mAttackStateChangeCallback);
    ai::removeDamageCallbackTiming(mActor, &mFallDamageCallback);
}

void SetBasicThrownEnemyDCCallback::loadParams() {}

void SetBasicThrownEnemyDCCallback::DamageCallbackA::call(u32* damage, s32* impulse,
                                                          u32* min_damage, u32* reaction_type,
                                                          u32* damage_type, u64 damage_info) {
    switch (*damage_type) {
    case 6:
    case 7:
    case 8:
        *damage_type = 22;
        break;
    case 25:
        *damage_type = 26;
        break;
    }
}

void SetBasicThrownEnemyDCCallback::DamageCallbackB::call(u32* damage, s32* impulse,
                                                          u32* min_damage, u32* reaction_type,
                                                          u32* damage_type, u64 damage_info) {
    if (*damage_type == 25)
        *damage_type = 26;
}

}  // namespace uking::behavior
