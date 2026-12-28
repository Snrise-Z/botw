#include "Game/Actor/Action/actionKick.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

namespace {

sead::Vector3f getUpDir(const ksys::phys::CharacterController* cc) {
    auto up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    return up;
}

}  // namespace

Kick::Kick(const InitArg& arg) : ActionEx(arg) {
    mMoveTrigger.init();
}

Kick::~Kick() = default;

bool Kick::init_(sead::Heap* heap) {
    return ActionEx::init_(heap);
}

void Kick::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS("Kick", false, 0, 0, -1.0f);
    mKickSucceeded = false;
    mState = State::Aiming;
    mRotationSpeed.value = mRotationSpeed.prev_value = mActor->getAngVelocity().length();
    act::getActorRotationMatrix(&mRotationMtx, mActor);
}

void Kick::loadParams_() {
    getStaticParam(&mPower_s, "Power");
    getStaticParam(&mUpRate_s, "UpRate");
    getStaticParam(&mDirAngle_s, "DirAngle");
    getStaticParam(&mCanKickArea_s, "CanKickArea");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void Kick::calc_() {
    ActionEx::calc_();
}

void Kick::rotateTowardTarget() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    act::getActorRotationMatrix(&mRotationMtx, mActor);
    const auto up = getUpDir(cc);

    ksys::act::ActorLinkConstDataAccess target;
    ksys::act::acquireActor(mTargetActor_d, &target);
    auto dir = target.getActorMtx().getTranslation() - mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    mRotationSpeed.lerp(*mRotSpeed_s, 0.1f);
    mRotationSpeed.updateStats();
    act::rotateMatrixTowardsDir(&mRotationMtx, dir, up, true, 0.12f, mRotationSpeed.value,
                                mRotationSpeed.value * 0.1f);
    act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);
}

}  // namespace uking::action
