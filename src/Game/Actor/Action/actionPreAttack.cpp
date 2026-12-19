#include "Game/Actor/Action/actionPreAttack.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

PreAttack::PreAttack(const InitArg& arg) : ksys::act::ai::Action(arg) {}

PreAttack::~PreAttack() = default;

bool PreAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void PreAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);

    const sead::Matrix34f& mtx = mActor->getMtx();
    sead::Vector3f front_dir{mtx.m[0][2], mtx.m[1][2], mtx.m[2][2]};
    uking::act::setCharacterControllerFrontDir(cc, front_dir);

    uking::ai::addDamageCallback(mActor, 4, &mDamageCallback);
}

void PreAttack::leave_() {
    uking::ai::removeDamageCallbackTiming(mActor, &mDamageCallback);
}

// NON_MATCHING: the compiler keeps the gravity and up direction in different registers, spills the
// up direction to the stack before rather than after the epsilon check, and copies the unit vector
// with integer instead of floating-point moves. Every computed value and branch is identical.
void PreAttack::calc_() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return setFailed();

    sead::Vector3f gravity = cc->mGravity;
    sead::Vector3f up = -gravity;
    const f32 gravity_length = gravity.length();
    if (gravity_length > 0.0f)
        up *= 1.0f / gravity_length;
    if (gravity_length < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    sead::Vector3f dir = *mTargetPos_d - mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);
    uking::act::rotateMatrixTowardsDir(&mRotationMtx, dir, up, true, 0.16f, *mTurnSpd_s,
                                       *mTurnSpd_s * 0.1f);
    uking::act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);
    uking::act::dampCharacterControllerVelocityExceptAlongDir(cc, cc->mLinearVelocity,
                                                              *mPosReduceRatio_s);

    if (isFinishedAS(0, 0))
        setFinished();
}

void PreAttack::loadParams_() {
    getStaticParam(&mTurnSpd_s, "TurnSpd");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::action
