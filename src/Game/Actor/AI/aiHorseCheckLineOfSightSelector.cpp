#include "Game/Actor/AI/aiHorseCheckLineOfSightSelector.h"

#include <math/seadVector.h>
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

HorseCheckLineOfSightSelector::HorseCheckLineOfSightSelector(const InitArg& arg)
    : CheckLineOfSightSelector(arg) {}

HorseCheckLineOfSightSelector::~HorseCheckLineOfSightSelector() = default;

bool HorseCheckLineOfSightSelector::init_(sead::Heap* heap) {
    return CheckLineOfSightSelector::init_(heap);
}

void HorseCheckLineOfSightSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    CheckLineOfSightSelector::enter_(params);
}

void HorseCheckLineOfSightSelector::calc_() {
    CheckLineOfSightSelector::calc_();
}

void HorseCheckLineOfSightSelector::leave_() {
    CheckLineOfSightSelector::leave_();
}

void HorseCheckLineOfSightSelector::loadParams_() {
    CheckLineOfSightSelector::loadParams_();
}

void HorseCheckLineOfSightSelector::getPreferredDir(sead::Vector3f& out) const {
    auto* rideable = mActor->getRideable();
    if (!rideable)
        return;

    // The move target is only usable once the animal move AI has set it.
    if (rideable->mMoveTargetPos.x != 0.0f || rideable->mMoveTargetPos.z != 0.0f)
        out.set(rideable->mMoveTargetPos);
}

}  // namespace uking::ai
