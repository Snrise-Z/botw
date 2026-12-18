#include "Game/Actor/Action/actionKeepPosInWater.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

KeepPosInWater::KeepPosInWater(const InitArg& arg) : WaitBase(arg) {}

KeepPosInWater::~KeepPosInWater() = default;

bool KeepPosInWater::init_(sead::Heap* heap) {
    return WaitBase::init_(heap);
}

void KeepPosInWater::enter_(ksys::act::ai::InlineParamPack* params) {
    WaitBase::enter_(params);

    ksys::phys::CharacterController* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    cc->setSpeed(0.0f);
    playAS(mASKeyName_s.cstr(), true, 0, 0, -1.0f);
}

void KeepPosInWater::leave_() {
    WaitBase::leave_();
}

void KeepPosInWater::loadParams_() {
    WaitBase::loadParams_();
    getStaticParam(&mForceTurnLimitSpeedStream_s, "ForceTurnLimitSpeedStream");
    getStaticParam(&mChaceFrontRate_s, "ChaceFrontRate");
    getStaticParam(&mChaceAngSpeedMax_s, "ChaceAngSpeedMax");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

// NON_MATCHING: the compiler keeps the normalized velocity value in memory and colours the stack
// slots differently, so the frame is 16 bytes larger and the instruction scheduling and value
// register assignment differ. The logic is identical.
void KeepPosInWater::calc_() {
    WaitBase::calc_();

    ksys::phys::CharacterController* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    // The original reads the actor's gravity here even though the value is not used afterwards.
    {
        sead::Vector3f gravity;
        uking::act::getActorGravity(&gravity, mActor);
    }
    sead::Matrix34f mtx;
    cc->getRigidBodyTransform(&mtx);

    sead::Vector3f velocity;
    cc->getLinearVelocity(&velocity);
    velocity.normalize();

    const f32 dot = velocity.dot(sead::Vector3f(mtx.m[0][2], mtx.m[1][2], mtx.m[2][2]));
    const f32 ratio = sead::Mathf::clamp((dot + 1.0f) * 0.5f, 0.0f, 1.0f);
    uking::act::dampCharacterControllerLinearVelocity(cc, ratio);

    sead::Vector3f forward(mActor->getMtx().m[0][2], mActor->getMtx().m[1][2],
                           mActor->getMtx().m[2][2]);

    sead::Vector3f move_velocity = cc->mMoveVelocity;
    const f32 speed = move_velocity.normalize();

    if (mActor->getInWater() && speed > *mForceTurnLimitSpeedStream_s) {
        const sead::Vector3f target(-move_velocity.x, -move_velocity.y, -move_velocity.z);
        uking::act::chaseVec(&forward, target, *mChaceFrontRate_s, *mChaceAngSpeedMax_s,
                             0.001745329238474369f);
        forward.normalize();
    }

    cc->updateVelocity(forward);
}

}  // namespace uking::action
