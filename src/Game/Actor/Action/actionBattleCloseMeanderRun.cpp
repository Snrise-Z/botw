#include "Game/Actor/Action/actionBattleCloseMeanderRun.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BattleCloseMeanderRun::BattleCloseMeanderRun(const InitArg& arg) : BattleCloseMoveAction(arg) {}

BattleCloseMeanderRun::~BattleCloseMeanderRun() = default;

// NON_MATCHING: the compiler schedules the zero Y store later while computing the horizontal
// path direction and uses different temporary registers for the X and Z differences.
void BattleCloseMeanderRun::enter_(ksys::act::ai::InlineParamPack* params) {
    BattleCloseMoveAction::enter_(params);
    playRunAS();

    mMeanderAngle = 0.0f;
    if (sead::GlobalRandom::instance()->getBool())
        mMeanderAngle = sead::Mathf::pi();
    mMeanderSpeed = 0.0f;
    mRemainingTurnAngle = 0.0f;
    mRunSpeed = 0.0f;
    mMeanderAcceleration = 0.3f;

    mActor->getMtx().getTranslation(mPathPosition);
    mPathDirection.set(mTargetPos_d->x - mPathPosition.x, 0.0f, mTargetPos_d->z - mPathPosition.z);
    mPathDirection.normalize();
    mPathStart = mPathPosition;
    mChangingDirection = false;
    mRestartAtHalfTurn = false;
    mMeandering = true;
}

void BattleCloseMeanderRun::loadParams_() {
    AvoidingCloseMoveActionBase::loadParams_();
    getStaticParam(&mMeanderWidth_s, "MeanderWidth");
    getStaticParam(&mMeanderSpeed_s, "MeanderSpeed");
    getStaticParam(&mJumpUpSpeedReduceRatio_s, "JumpUpSpeedReduceRatio");
}

void BattleCloseMeanderRun::calc_() {
    BattleCloseMoveAction::calc_();
    if (*mJumpUpSpeedReduceRatio_s < 1.0f) {
        if (auto* cc = mActor->getCharacterController())
            act::dampCharacterUpwardVelocity(cc, *mJumpUpSpeedReduceRatio_s);
    }
}

f32 BattleCloseMeanderRun::getSpeed() const {
    return mMeandering ? mRunSpeed : *mSpeed_s;
}

void BattleCloseMeanderRun::playRunAS() {
    playAS("Run", true, 0, 0, -1.0f);
}

}  // namespace uking::action
