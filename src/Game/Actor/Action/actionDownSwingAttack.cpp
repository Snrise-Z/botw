#include "Game/Actor/Action/actionDownSwingAttack.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

namespace {

sead::Vector3f getOppositeDir(const sead::Vector3f& dir) {
    auto opposite = -dir;
    if (opposite.normalize() < sead::Mathf::epsilon())
        opposite = sead::Vector3f::ey;
    return opposite;
}

}  // namespace

// NON_MATCHING: The callback links are cleared before the parameter block, using a separate store
// for the first link instead of pairing it with the callback's vptr.
DownSwingAttack::DownSwingAttack(const InitArg& arg) : ActionEx(arg) {}

DownSwingAttack::~DownSwingAttack() = default;

void DownSwingAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionEx::enter_(params);
}

void DownSwingAttack::leave_() {
    ActionEx::leave_();
}

void DownSwingAttack::loadParams_() {
    if (!mActor->getParam())
        return;

    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mJustAvoidCheckLength_s, "JustAvoidCheckLength");
    getStaticParam(&mJustAvoidCheckAngle_s, "JustAvoidCheckAngle");
    getStaticParam(&mLoopTime_s, "LoopTime");
    getStaticParam(&mLoopTimeRand_s, "LoopTimeRand");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsSpecialAttack_s, "IsSpecialAttack");
    getStaticParam(&mSpecialAttackRadius_s, "SpecialAttackRadius");
    getStaticParam(&mSpineControlOffsetY_s, "SpineControlOffsetY");
}

void DownSwingAttack::calc_() {
    ActionEx::calc_();
}

// NON_MATCHING: The direction, up vector and projection normal occupy different stack slots.
void DownSwingAttack::rotateTowardsTarget() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    act::getActorRotationMatrix(&mRotationMtx, mActor);
    const auto up = getOppositeDir(cc->mGravity);

    auto dir = *mTargetPos_d;
    dir -= mActor->getMtx().getTranslation();
    const auto normal = getOppositeDir(up);
    ksys::util::projectOnPlane(&dir, dir, normal);
    dir.normalize();

    mRotationSpeed.lerp(*mRotSpeed_s, 0.12f, *mRotSpeed_s * 0.25f, *mRotSpeed_s * 0.1f);
    mRotationSpeed.updateStats();
    act::rotateMatrixTowardsDir(&mRotationMtx, dir, up, true, 0.15f, sead::Mathf::pi2(), 0.0f);
    act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);
}

bool DownSwingAttack::isChangeable() const {
    return false;
}

}  // namespace uking::action
