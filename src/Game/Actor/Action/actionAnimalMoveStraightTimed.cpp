#include "Game/Actor/Action/actionAnimalMoveStraightTimed.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacterParam.h"

namespace uking::action {

AnimalMoveStraightTimed::AnimalMoveStraightTimed(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AnimalMoveStraightTimed::~AnimalMoveStraightTimed() = default;

bool AnimalMoveStraightTimed::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AnimalMoveStraightTimed::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(*mFramesUntilFinish_s);

    auto* rideable = mActor->getRideableUnchecked();
    if (!rideable) {
        setFailed();
        return;
    }

    const s32 min_gear = *mMinUseGear_s;
    const s32 max_gear = *mMaxUseGear_s;
    const s32 gear = sead::GlobalRandom::instance()->getS32Range(min_gear, max_gear);
    uking::act::setAnimalGear(rideable, static_cast<u32>(*mUseGearType_s), gear);
}

void AnimalMoveStraightTimed::leave_() {
    if (auto* nav_mesh = mActor->getNavMeshCharacter())
        nav_mesh->clearDesiredVelocity();
}

void AnimalMoveStraightTimed::loadParams_() {
    getStaticParam(&mFramesUntilFinish_s, "FramesUntilFinish");
    getStaticParam(&mMinUseGear_s, "MinUseGear");
    getStaticParam(&mMaxUseGear_s, "MaxUseGear");
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mMinGearAtAutoGearDown_s, "MinGearAtAutoGearDown");
    getStaticParam(&mLOSCheckTimeAhead_s, "LOSCheckTimeAhead");
    getStaticParam(&mIsFinishOnLOSCheckFail_s, "IsFinishOnLOSCheckFail");
    getStaticParam(&mUseDesiredMoveDir_s, "UseDesiredMoveDir");
    getStaticParam(&mIsAutoGearDownEnabled_s, "IsAutoGearDownEnabled");
}

// NON_MATCHING: code generation only. The original spills the nav mesh character's velocity and
// the gear values to the stack and keeps a larger frame, while this build keeps them in registers;
// the velocity load, the line-of-sight arithmetic and the register allocation are scheduled
// differently, and the gear-selection and some comparison conditions use the opposite operand
// order and unsigned form (the magnitude test rejects NaN through its unordered branch, so the
// separate NaN test the original emits is not needed). Every call, branch and computed value (the
// timer, the line-of-sight end position, the speed and the animal velocity) is the same.
void AnimalMoveStraightTimed::calc_() {
    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon())
        setFinished();

    auto* rideable = mActor->getRideableUnchecked();
    auto* as_list = mActor->getASList();
    auto* cc = mActor->getCharacterController();
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!rideable || !as_list || !cc || !nav_mesh) {
        setFailed();
        return;
    }

    if (*mIsFinishOnLOSCheckFail_s) {
        const sead::Vector3f velocity = cc->mVelocity;
        const u8 gear_value = rideable->mASController.mRequestedGear != 0 ?
                                  rideable->mASController.mRequestedGear :
                                  rideable->mASController.mCurrentGear;
        const s32 gear_type = rideable->mASController.mRequestedGearType;

        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        const f32 lookahead = rideable->getGearSpeed(gear_value, gear_type).x *
                              rideable->mBasePlayRate * *mLOSCheckTimeAhead_s / 30.0f;
        const sead::Vector3f to = actor_pos + velocity * lookahead;

        sead::Vector3f hit;
        if (!uking::act::checkNavMeshLineOfSightFromPosToPosWithAgentMargin(
                0.0f, -1.0f, mActor, actor_pos, to, &hit, -1)) {
            setFinished();
        }
    }

    uking::act::updateAnimalMotionFromAS(rideable, as_list, cc);

    const u8 gear_value = rideable->mASController.mRequestedGear != 0 ?
                              rideable->mASController.mRequestedGear :
                              rideable->mASController.mCurrentGear;
    const s32 gear = sead::Mathi::max(gear_value, 1);
    const s32 gear_type = *mUseGearType_s;
    const f32 speed = rideable->getGearSpeed(gear, gear_type).x * rideable->mBasePlayRate;

    if (nav_mesh->mCharacter->mController->mMaxSpeed <= speed) {
        f32 value = speed;
        if (sead::Mathf::abs(speed) > sead::Mathf::maxNumber())
            value = ksys::phys::NavMeshCharacterParam::cDefaultLimit;

        nav_mesh->mCS.lock();
        nav_mesh->mMaxSpeed = value;
        nav_mesh->mFlags.fetchOr(0x800);
        nav_mesh->mCS.unlock();
    }

    if (speed >= 0.0f && sead::Mathf::abs(speed) <= sead::Mathf::maxNumber()) {
        nav_mesh->mCS.lock();
        nav_mesh->mDesiredSpeed = speed;
        nav_mesh->mFlags.fetchOr(0x400);
        nav_mesh->mCS.unlock();
    }

    sead::Vector3f dir = *mUseDesiredMoveDir_s ? rideable->mMoveTargetPos : sead::Vector3f::zero;
    if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f)
        dir = cc->mVelocity;

    nav_mesh->setDesiredVelocity(dir * speed);
    uking::act::setAnimalGear(rideable, static_cast<u32>(*mUseGearType_s), gear);
}

}  // namespace uking::action
