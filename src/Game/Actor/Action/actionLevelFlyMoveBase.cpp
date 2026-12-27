#include "Game/Actor/Action/actionLevelFlyMoveBase.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

LevelFlyMoveBase::LevelFlyMoveBase(const InitArg& arg)
    : ksys::act::ai::Action(arg), mFlyHeightMinChecker(this) {}

LevelFlyMoveBase::~LevelFlyMoveBase() = default;

bool LevelFlyMoveBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LevelFlyMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void LevelFlyMoveBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void LevelFlyMoveBase::loadParams_() {
    getStaticParam(&mXZSpeed_s, "XZSpeed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mHorizontalFinRadius_s, "HorizontalFinRadius");
    getStaticParam(&mVerticalFinLength_s, "VerticalFinLength");
    getStaticParam(&mTargetHeightOffset_s, "TargetHeightOffset");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mRiseSpeed_s, "RiseSpeed");
    getStaticParam(&mDownSpeed_s, "DownSpeed");
    getStaticParam(&mCheckStopSpeed_s, "CheckStopSpeed");
    getStaticParam(&mVibrateMemoryStep_s, "VibrateMemoryStep");
    getStaticParam(&mVibrateCheckFrame_s, "VibrateCheckFrame");
    getStaticParam(&mVibrateStopCheck_s, "VibrateStopCheck");
    getStaticParam(&mIsOverRise_s, "IsOverRise");
    getStaticParam(&mIsSlowDownNearGoal_s, "IsSlowDownNearGoal");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    mFlyHeightMinChecker.loadParams();
    getAITreeVariable(&mRefPosVibrateChecker_a, "RefPosVibrateChecker");
}

void LevelFlyMoveBase::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: The vertical component is loaded together with a horizontal component of the
// target.
bool LevelFlyMoveBase::isTargetReached() {
    const auto pos = mActor->getMtx().getTranslation();
    sead::Vector3f target;
    getTargetPos(&target);
    const auto diff = target - pos;
    if (sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z) <= *mHorizontalFinRadius_s)
        return sead::Mathf::abs(diff.y) <= *mVerticalFinLength_s;
    return false;
}

bool LevelFlyMoveBase::isWithinHorizontalFinRadius() {
    const auto pos = mActor->getMtx().getTranslation();
    sead::Vector3f target;
    getTargetPos(&target);
    const auto diff = target - pos;
    return sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z) <= *mHorizontalFinRadius_s;
}

void LevelFlyMoveBase::getTargetPos(sead::Vector3f* out) {
    if (out) {
        out->e = mTargetPos_d->e;
        out->y += *mTargetHeightOffset_s;
    }
}

// NON_MATCHING: The target position and desired speed use separate stack slots instead of sharing
// one.
void LevelFlyMoveBase::updateMoveSpeed(f32 target_speed, ksys::VFRValue* speed,
                                       const sead::Vector3f& front_dir,
                                       const sead::Vector3f& target_dir) {
    if (!speed)
        return;

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, front_dir, target_dir, sead::Vector3f::ey);
    f32 step = (speed->value > *mXZSpeed_s ? speed->value : *mXZSpeed_s) * 0.1f;
    bool slow_down = false;
    if (*mIsSlowDownNearGoal_s) {
        const auto pos = mActor->getMtx().getTranslation();
        sead::Vector3f target;
        getTargetPos(&target);
        const auto diff = target - pos;
        slow_down =
            sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z) <= *mHorizontalFinRadius_s * 2.0f;
    }

    f32 desired;
    if (slow_down && isWithinHorizontalFinRadius()) {
        desired = 0.0f;
    } else if (slow_down || angle > *mRotSpd_s * 2.5) {
        desired = *mXZSpeed_s * 0.5f;
        step *= 0.5f;
    } else {
        desired = *mXZSpeed_s;
    }
    speed->chase(desired, step);
    speed->setToMin(target_speed);
    speed->updateStats();
}

}  // namespace uking::action
