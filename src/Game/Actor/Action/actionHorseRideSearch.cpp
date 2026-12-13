#include "Game/Actor/Action/actionHorseRideSearch.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

HorseRideSearch::HorseRideSearch(const InitArg& arg) : HorseRideBase(arg), mSender(*mActor) {}

HorseRideSearch::~HorseRideSearch() = default;

bool HorseRideSearch::init_(sead::Heap* heap) {
    return HorseRideBase::init_(heap);
}

void HorseRideSearch::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideBase::enter_(params);

    mTimer.reset(5.0f);
    setASAndSyncSecondSlot(this, "HorseSearch", true);
    mFlags.reset(Flag::Changeable);

    if (auto* horse = uking::ai::getRideHorseActor(mActor))
        mSender.sendMessageToActor(*horse, true);
}

void HorseRideSearch::leave_() {
    HorseRideBase::leave_();
}

void HorseRideSearch::loadParams_() {
    HorseRideBase::loadParams_();
}

void HorseRideSearch::calc_() {
    HorseRideBase::calc_();

    if (mTimer.value <= sead::Mathf::epsilon())
        mFlags.set(Flag::Changeable);
    else
        mTimer.update();
}

bool HorseRideSearch::isFinished() const {
    return isFinishedParamAS(this);
}

}  // namespace uking::action
