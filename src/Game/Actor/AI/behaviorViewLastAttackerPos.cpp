#include "Game/Actor/AI/behaviorViewLastAttackerPos.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"

namespace uking::behavior {

ViewLastAttackerPos::ViewLastAttackerPos(const InitArg& arg) : NeckControlBase(arg) {}

ViewLastAttackerPos::~ViewLastAttackerPos() = default;

bool ViewLastAttackerPos::init_(sead::Heap* heap) {
    return NeckControlBase::init_(heap);
}

void ViewLastAttackerPos::enter() {
    NeckControlBase::enter();
}

void ViewLastAttackerPos::calc() {
    NeckControlBase::calc();
}

void ViewLastAttackerPos::leave() {
    NeckControlBase::leave();
}

void ViewLastAttackerPos::loadParams() {
    NeckControlBase::loadParams();
}

void ViewLastAttackerPos::calcLookAtPos(sead::Vector3f* pos) const {
    const auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    if (enemy->mInterestTargetOffsetEnabled) {
        mActor->getMtx().getTranslation(*pos);
        uking::ai::addBoneControlBoneHeightToPos(*pos, mActor);
        *pos -= enemy->mInterestTargetOffset;
    } else {
        *pos = enemy->getInterestTargetLookAtPos();
    }
}

}  // namespace uking::behavior
