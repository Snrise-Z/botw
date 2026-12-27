#include "Game/Actor/Action/actionAnimalMoveBase.h"

#include <random/seadGlobalRandom.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

AnimalMoveBase::AnimalMoveBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AnimalMoveBase::~AnimalMoveBase() = default;

bool AnimalMoveBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: The compiler keeps the gear command in a register instead of spilling it
// and schedules the gear call's arguments in a different order.
void AnimalMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    auto* rideable = mActor->getRideableUnchecked();
    if (!rideable) {
        setFailed();
        return;
    }

    // The configured gear range is inclusive. Even a single valid gear consumes a draw.
    const s32 max_gear = *mMaxUseGear_s;
    const s32 min_gear = *mMinUseGear_s;
    if (max_gear < min_gear)
        mGear = min_gear;
    else
        mGear = sead::GlobalRandom::instance()->getS32Range(min_gear, max_gear + 1);

    s32 gear = mGear;
    if (*mCanUseHorseGearInput_s && rideable->mGearCommand > 0)
        gear = rideable->mGearCommand;
    act::setAnimalGear(rideable, u32(*mUseGearType_s), gear);
    rideable->mASController.clearRequestedAS(false);
}

void AnimalMoveBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void AnimalMoveBase::loadParams_() {
    getStaticParam(&mMinUseGear_s, "MinUseGear");
    getStaticParam(&mMaxUseGear_s, "MaxUseGear");
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mMinGearAtAutoGearDown_s, "MinGearAtAutoGearDown");
    getStaticParam(&mGoalDistanceTolerance_s, "GoalDistanceTolerance");
    getStaticParam(&mCanUseHorseGearInput_s, "CanUseHorseGearInput");
    getStaticParam(&mIsAutoGearDownEnabled_s, "IsAutoGearDownEnabled");
    getStaticParam(&mHasToDecelerateNearGoal_s, "HasToDecelerateNearGoal");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void AnimalMoveBase::calc_() {
    ksys::act::ai::Action::calc_();
}

sead::Vector3f* AnimalMoveBase::getTargetPos() {
    return mTargetPos_d;
}

bool AnimalMoveBase::isGoalReached(f32 distance) {
    return false;
}

bool AnimalMoveBase::isMoveDirClear(const sead::Vector3f& dir, f32 speed) {
    const f32 length = ksys::VFR::instance()->getDeltaFrame() * speed * 2.0f;
    if (length > 0.0f &&
        act::checkNavMeshLineOfSightAlongDir(length, mActor, dir, nullptr, 1, nullptr)) {
        return false;
    }
    return true;
}

// NON_MATCHING: The same gear arguments are zero-extended using 32-bit moves instead of masks.
bool AnimalMoveBase::updateMoveToDir(act::RideableBase* rideable, s32 gear_type, s32 gear,
                                     s32 min_gear, const sead::Vector3f& dir) {
    return rideable->updateMoveToDir(u32(gear_type), gear, min_gear, dir, 0);
}

}  // namespace uking::action
