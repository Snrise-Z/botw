#include "Game/Actor/Action/actionGrabAndShoot.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

namespace {
sead::Vector3f getUpDir(const ksys::phys::CharacterController* cc) {
    sead::Vector3f up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    return up;
}
}  // namespace

// NON_MATCHING: the compiler computes the address of mMoveSpeed and clears the last two
// parameter pointers before finishing the vtable address calculation.
GrabAndShoot::GrabAndShoot(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GrabAndShoot::~GrabAndShoot() = default;

bool GrabAndShoot::isChangeable() const {
    return false;
}

void GrabAndShoot::enter_(ksys::act::ai::InlineParamPack*) {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    playAS("GrabAndShoot", false, 0, 0, -1.0f);

    sead::Vector3f front_dir = mActor->getVelocity();
    mMoveSpeed.value = front_dir.normalize();
    mMoveSpeed.prev_value = mMoveSpeed.value;
    act::setCharacterControllerFrontDir(cc, front_dir);

    // Keep only the rotation about the controller's up axis.
    sead::Vector3f angular_velocity = mActor->getAngVelocity();
    ksys::util::projectOnNormal(&angular_velocity, angular_velocity, getUpDir(cc));
    cc->setAngularVelocity(angular_velocity);
    act::getActorRotationMatrix(&mRotationMtx, mActor);
    mGrabPhase = 0;
}

void GrabAndShoot::leave_() {
    ksys::act::ai::Action::leave_();
}

void GrabAndShoot::loadParams_() {
    getStaticParam(&mGrabIdx_s, "GrabIdx");
    getStaticParam(&mShootSpeed_s, "ShootSpeed");
    getStaticParam(&mShootAng_s, "ShootAng");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mBlurMax_s, "BlurMax");
}

void GrabAndShoot::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
