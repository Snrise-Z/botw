#include "Game/Actor/AI/aiStunWithDamageReaction.h"
#include "Game/Actor/actEnemy.h"

namespace uking::ai {

StunWithDamageReaction::StunWithDamageReaction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

StunWithDamageReaction::~StunWithDamageReaction() = default;

bool StunWithDamageReaction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void StunWithDamageReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    mStunTimer = *mTimer_s;
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mInterestTargetFlags.setBit(3);
    changeChild("気絶", params);
    mFirstFrame = true;
}

void StunWithDamageReaction::leave_() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mInterestTargetFlags.resetBit(3);
}

void StunWithDamageReaction::loadParams_() {
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mForceEndLifeRatio_s, "ForceEndLifeRatio");
}

}  // namespace uking::ai
