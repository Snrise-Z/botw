#include "Game/Actor/AI/aiTargetKnockBackBasePos.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetKnockBackBasePos::TargetKnockBackBasePos(const InitArg& arg) : TargetActorPos(arg) {}

TargetKnockBackBasePos::~TargetKnockBackBasePos() = default;

bool TargetKnockBackBasePos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetKnockBackBasePos::enter_(ksys::act::ai::InlineParamPack* params) {
    getDamageImpactDir(&mTargetPos, mActor, uking::act::getDamageMgrDerived(mActor));

    // The target position is on the opposite side of the actor, away from the impact.
    mTargetPos *= -3.0f;
    mTargetPos += mActor->getMtx().getTranslation();

    TargetActorPos::enter_(params);
}

void TargetKnockBackBasePos::calc_() {
    TargetActorPos::calc_();
}

void TargetKnockBackBasePos::leave_() {
    TargetActorPos::leave_();
}

void TargetKnockBackBasePos::loadParams_() {
    TargetActorPos::loadParams_();
}

void TargetKnockBackBasePos::getTargetPos(sead::Vector3f* pos) const {
    *pos = mTargetPos;
}

}  // namespace uking::ai
