#include "Game/Actor/AI/aiPriestIronBallAttack.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

PriestIronBallAttack::PriestIronBallAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PriestIronBallAttack::~PriestIronBallAttack() = default;

bool PriestIronBallAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PriestIronBallAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("投擲", &pack);

    auto* body = mActor->getMainBody();
    if (!body)
        return;

    // The iron ball is launched from the boss's position along its forward axis towards the
    // target position, with the configured pitch range and a random yaw spread of a quarter turn.
    const sead::Vector3f target = *mTargetPos_d;
    const sead::Vector3f from = mActor->getMtx().getTranslation();

    const f32 half_pi = sead::Mathf::pi() / 2.0f;
    const sead::Vector3f pitch_min(*mShootPitchMin_s, -half_pi, 0.0f);
    const sead::Vector3f pitch_max(*mShootPitchMax_s, half_pi, 0.0f);

    sead::Vector3f dir = mActor->getMtx().getBase(2);
    dir.normalize();

    sead::Vector3f gravity;
    uking::act::getActorGravity(&gravity, mActor);

    sead::Vector3f velocity;
    uking::ai::calcRandomizedLaunchVelocityTowardTarget(&velocity, &target, &from, &dir, &pitch_min,
                                                        &pitch_max, *mSpeed_s,
                                                        gravity.y * 0.0011111111f, *mNoise_s);

    // The launch velocity is expressed in physics ticks rather than per second, as are the
    // rigid body velocities.
    velocity *= 30.0f;
    body->setLinearVelocity(velocity);
}

void PriestIronBallAttack::calc_() {
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void PriestIronBallAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PriestIronBallAttack::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mShootPitchMin_s, "ShootPitchMin");
    getStaticParam(&mShootPitchMax_s, "ShootPitchMax");
    getStaticParam(&mNoise_s, "Noise");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
