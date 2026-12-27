#include "Game/Actor/Horse/Action/actionAnimalMoveGuidedBase.h"

#include <random/seadGlobalRandom.h>
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

AnimalMoveGuidedBase::AnimalMoveGuidedBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool AnimalMoveGuidedBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AnimalMoveGuidedBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    auto* rideable = mActor->getRideableUnchecked();
    if (!rideable) {
        setFailed();
        return;
    }

    const s32 max_gear = *mMaxUseGear_s;
    const s32 min_gear = *mMinUseGear_s;
    if (max_gear < min_gear)
        mGear = min_gear;
    else
        mGear = sead::GlobalRandom::instance()->getS32Range(min_gear, max_gear + 1);

    rideable->cancelRequestedASByNames(act::cASNameRideableDamage.cstr(),
                                       act::cASNameRideableCourbette.cstr(), nullptr);
    mMoveFlags = 0;
}

void AnimalMoveGuidedBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void AnimalMoveGuidedBase::loadParams_() {
    getStaticParam(&mMinUseGear_s, "MinUseGear");
    getStaticParam(&mMaxUseGear_s, "MaxUseGear");
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mAutoStopAndTurnMode_s, "AutoStopAndTurnMode");
    getStaticParam(&mMinGearAtAutoGearDown_s, "MinGearAtAutoGearDown");
    getStaticParam(&mGoalDistanceTolerance_s, "GoalDistanceTolerance");
    getStaticParam(&mCanUseHorseGearInput_s, "CanUseHorseGearInput");
    getStaticParam(&mIsAutoGearDownEnabled_s, "IsAutoGearDownEnabled");
    getStaticParam(&mHasToDecelerateNearGoal_s, "HasToDecelerateNearGoal");
    getStaticParam(&mWaitUntilPathSucceeded_s, "WaitUntilPathSucceeded");
}

void AnimalMoveGuidedBase::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
