#include "Game/Actor/Action/actionTurnIgnite.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

TurnIgnite::TurnIgnite(const InitArg& arg) : StopASIgnite(arg) {}

TurnIgnite::~TurnIgnite() = default;

bool TurnIgnite::init_(sead::Heap* heap) {
    return StopASIgnite::init_(heap);
}

// NON_MATCHING: codegen only. The compiler negates the gravity components into different
// registers and emits the store of the negated direction before the branch that skips the
// normalisation, so the store is duplicated instead of being sunk to the merge point. The same
// values are computed, stored and passed to the same calls.
void TurnIgnite::enter_(ksys::act::ai::InlineParamPack* params) {
    StopASIgnite::enter_(params);

    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    sead::Vector3f up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    sead::Vector3f vel_dir = mActor->getVelocity();
    ksys::util::projectOnPlane(&vel_dir, vel_dir, up);
    mSpeedVFR.value = mSpeedVFR.prev_value = vel_dir.normalize();
    uking::act::setCharacterControllerFrontDir(cc, vel_dir);

    mRotSpdVFR.value = mRotSpdVFR.prev_value = mActor->getAngVelocity().length();

    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);

    sead::Vector3f dir = *mTargetPos_d - mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    sead::Vector3f front_dir;
    mActor->getMtx().getBase(front_dir, 2);
    ksys::util::projectOnPlane(&front_dir, front_dir, up);
    front_dir.normalize();

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, front_dir, dir, sead::Vector3f::zero);

    // AS object 9 receives the vertical component of the turn axis scaled by the turn angle, in
    // degrees.
    mActor->getASList()->setObjectValue(9, 0, sead::Mathf::rad2deg(angle) * axis.y);

    mFlags.set(Flag::Changeable);
}

void TurnIgnite::leave_() {
    StopASIgnite::leave_();
}

void TurnIgnite::loadParams_() {
    StopASIgnite::loadParams_();
    getStaticParam(&mRotSpd_s, "RotSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: codegen only. As in enter_, the negated gravity direction is stored to the stack
// before the normalisation branch and stored again at the merge point, and the target/translation
// difference is computed with different register allocation. The same values are computed and the
// same calls are made in the same order.
void TurnIgnite::calc_() {
    StopASIgnite::calc_();

    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    sead::Vector3f up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);

    mSpeedVFR *= 0.7f;
    mSpeedVFR.updateStats();

    sead::Vector3f dir = *mTargetPos_d - mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    mRotSpdVFR.lerp(*mRotSpd_s, 0.16f, *mRotSpd_s / 10.0f);
    mRotSpdVFR.updateStats();

    uking::act::rotateMatrixTowardsDir(&mRotationMtx, dir, up, true, 0.16f, mRotSpdVFR.value,
                                       mRotSpdVFR.value / 10.0f);
    cc->setSpeed(mSpeedVFR.value * 30.0f);
    uking::act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);
}

}  // namespace uking::action
