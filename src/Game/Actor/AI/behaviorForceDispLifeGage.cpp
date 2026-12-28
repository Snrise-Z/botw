#include "Game/Actor/AI/behaviorForceDispLifeGage.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actEnemy.h"

namespace uking::behavior {

static constexpr u32 ForceDisplay = 1 << 17;

ForceDispLifeGage::ForceDispLifeGage(const InitArg& arg) : Behavior(arg) {}

ForceDispLifeGage::~ForceDispLifeGage() = default;

bool ForceDispLifeGage::init_(sead::Heap*) {
    return true;
}

void ForceDispLifeGage::enter() {
    if (*mIsOnlyPlayer_s)
        return;

    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->mInterestTargetFlags.set(ForceDisplay);
}

void ForceDispLifeGage::calc() {
    if (!*mIsOnlyPlayer_s)
        return;

    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->mInterestTargetFlags.change(ForceDisplay, isTargetPlayerOrDamage());
}

// NON_MATCHING: clang masks and compares the 32-bit damage flags without widening them.
bool ForceDispLifeGage::isTargetPlayerOrDamage() const {
    if (ai::getEnemyTargetLinkOrEmpty(mActor)->hasProcInCalcState())
        return ai::isEnemyTargetPlayer(mActor);

    if (auto* damage = sead::DynamicCast<act::DamageManagerBase>(mActor->getDamageMgr())) {
        if ((damage->getFlags2() & 0xffff0000) == 0x10000)
            return true;
    }
    return false;
}

void ForceDispLifeGage::leave() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->mInterestTargetFlags.reset(ForceDisplay);
}

void ForceDispLifeGage::loadParams() {
    getBool(&mIsOnlyPlayer_s, "IsOnlyPlayer");
}

}  // namespace uking::behavior
