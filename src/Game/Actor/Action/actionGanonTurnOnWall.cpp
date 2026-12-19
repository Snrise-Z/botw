#include "Game/Actor/Action/actionGanonTurnOnWall.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

GanonTurnOnWall::GanonTurnOnWall(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GanonTurnOnWall::~GanonTurnOnWall() = default;

bool GanonTurnOnWall::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void GanonTurnOnWall::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mActor->getCharacterController())
        return;

    sead::Vector3f gravity_dir;
    getGravityDir(&gravity_dir);
    gravity_dir.normalize();

    mRotSpdVFR.value = mRotSpdVFR.prev_value = mActor->getAngVelocity().length();

    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);

    sead::Vector3f dir = *mTargetPos_d;
    dir -= mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, gravity_dir);
    dir.normalize();

    sead::Vector3f front_dir;
    mActor->getMtx().getBase(front_dir, 2);
    ksys::util::projectOnPlane(&front_dir, front_dir, gravity_dir);
    front_dir.normalize();

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, front_dir, dir, sead::Vector3f::zero);

    // AS object 9 receives the vertical component of the turn axis scaled by the turn angle,
    // in degrees.
    mActor->getASList()->setObjectValue(9, 0, sead::Mathf::rad2deg(angle) * axis.y);

    playAS("Turn_Up", false, 0, 0, -1.0f);

    if (*mIsChangeable_s)
        mFlags.set(Flag::Changeable);
    else
        mFlags.reset(Flag::Changeable);
}

void GanonTurnOnWall::leave_() {
    ksys::act::ai::Action::leave_();
}

void GanonTurnOnWall::loadParams_() {
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GanonTurnOnWall::calc_() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return setFailed();

    sead::Vector3f gravity_dir;
    getGravityDir(&gravity_dir);
    gravity_dir.normalize();

    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);
    dampVelocity(*mPosReduceRatio_s);

    const sead::Vector3f translation = mActor->getMtx().getTranslation();
    sead::Vector3f dir = *mTargetPos_d;
    dir -= translation;
    ksys::util::projectOnPlane(&dir, dir, gravity_dir);
    dir.normalize();

    mRotSpdVFR.lerp(*mRotSpd_s, 0.16f, *mRotSpd_s / 10.0f);
    mRotSpdVFR.updateStats();

    uking::act::rotateMatrixTowardsDir(&mRotationMtx, dir, gravity_dir, true, *mBaseRotRatio_s,
                                       mRotSpdVFR.value, mRotSpdVFR.value / 10.0f);
    uking::act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);

    sead::Vector3f front_dir;
    mActor->getMtx().getBase(front_dir, 2);
    const f32 facing_dot = front_dir.dot(dir);
    const f32 finish_dot = sead::Mathf::cos(*mFinRotate_s);
    if (canFinish() && facing_dot >= finish_dot)
        setFinished();
}

void GanonTurnOnWall::dampVelocity(f32 ratio) {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    uking::act::dampCharacterControllerVelocityExceptAlongDir(cc, cc->mGravity, ratio);
}

void GanonTurnOnWall::getGravityDir(sead::Vector3f* out) {
    auto* cc = mActor->getCharacterController();
    if (cc)
        out->set(cc->mGravity);
    else
        out->set(sead::Vector3f::zero);
}

bool GanonTurnOnWall::canFinish() {
    return true;
}

}  // namespace uking::action
