#include "Game/Actor/Action/actionGolemThrowPartsToTarget.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

GolemThrowPartsToTarget::GolemThrowPartsToTarget(const InitArg& arg) : GolemThrowPartsBase(arg) {}

GolemThrowPartsToTarget::~GolemThrowPartsToTarget() = default;

bool GolemThrowPartsToTarget::init_(sead::Heap* heap) {
    return GolemThrowPartsBase::init_(heap);
}

void GolemThrowPartsToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    GolemThrowPartsBase::enter_(params);
}

void GolemThrowPartsToTarget::leave_() {
    GolemThrowPartsBase::leave_();
}

void GolemThrowPartsToTarget::loadParams_() {
    GolemThrowPartsBase::loadParams_();
    getStaticParam(&mShootPitchMin_s, "ShootPitchMin");
    getStaticParam(&mShootPitchMax_s, "ShootPitchMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GolemThrowPartsToTarget::calc_() {
    GolemThrowPartsBase::calc_();
}

// NON_MATCHING: codegen only. The original keeps the unused getBase(2).length() statement below
// (only the square root slow-path call it may perform survives); this build's optimizer elides
// that statement, so the function is smaller and a few stack slots are assigned different
// offsets. The values written to the velocity, the angular velocity and the transform are
// identical.
void GolemThrowPartsToTarget::calcPartLaunchVelocityAndMtx(sead::Vector3f* velocity,
                                                           sead::Vector3f* ang_vel,
                                                           sead::Matrix34f* mtx,
                                                           ksys::phys::RigidBody* rb) {
    if (!velocity || !ang_vel || !mtx)
        return;

    if (!rb) {
        velocity->set(0.0f, 0.0f, 0.0f);
        ang_vel->set(0.0f, 0.0f, 0.0f);
        *mtx = getActor()->getMtx();
        return;
    }

    rb->getTransform(mtx);
    *ang_vel = rb->getAngularVelocity() * (1.0f / 30.0f);

    sead::Vector3f dir = rb->getLinearVelocity() * (1.0f / 30.0f);
    const f32 speed = dir.normalize();

    // The original computes the length of the actor's forward vector here; the result is unused.
    (void)getActor()->getMtx().getBase(2).length();

    // The pitch limits are combined with the yaw limits of the launch cone.
    const f32 half_pi = sead::Mathf::pi() / 2.0f;
    const sead::Vector3f pitch_min(*mShootPitchMin_s, -half_pi, 0.0f);
    const sead::Vector3f pitch_max(*mShootPitchMax_s, half_pi, 0.0f);

    sead::Vector3f center_of_mass;
    rb->getCenterOfMassInWorld(&center_of_mass);

    sead::Vector3f gravity;
    uking::act::getActorGravity(&gravity, getActor());

    uking::ai::calcRandomizedLaunchVelocityTowardTarget(velocity, mTargetPos_d, &center_of_mass,
                                                        &dir, &pitch_min, &pitch_max, speed,
                                                        gravity.y * 0.0011111111f, 0.1f);

    if (velocity->isNan()) {
        getActor()->onInvalidState();
        velocity->set(0.0f, 0.0f, 0.0f);
    }
}

}  // namespace uking::action
