#include "Game/Actor/Action/actionBackStepAttack.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BackStepAttack::BackStepAttack(const InitArg& arg) : BackStepBase(arg) {}

BackStepAttack::~BackStepAttack() = default;

void BackStepAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    BackStepBase::enter_(params);
}

void BackStepAttack::leave_() {
    BackStepBase::leave_();
}

void BackStepAttack::loadParams_() {
    BackStepBase::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mMoveDist_s, "MoveDist");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
}

void BackStepAttack::calc_() {
    BackStepBase::calc_();
}

void BackStepAttack::playStartAS() {
    playAS("BackStepStart", false, 0, 0, -1.0f);
}

void BackStepAttack::playLoopAS() {
    playAS("BackStep", false, 0, 0, -1.0f);
}

void BackStepAttack::playPreLandAS() {
    playAS("BackStepPreLand", false, 0, 0, -1.0f);
}

void BackStepAttack::playEndAS() {
    playAS("AttackStep", false, 0, 0, -1.0f);
}

void BackStepAttack::applyStopRotSpeedRatio() {
    if (mAttackState == AttackState::Inactive) {
        rotateCharacterControllerTowardsReversedDir();
        return;
    }

    if (auto* cc = mActor->getCharacterController())
        act::dampCharacterControllerAngularVelocity(cc, 0.1f);
}

}  // namespace uking::action
