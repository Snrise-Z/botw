#include "Game/Actor/AI/aiHorseRideShootingEnemyBattle.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

HorseRideShootingEnemyBattle::HorseRideShootingEnemyBattle(const InitArg& arg)
    : ShootingEnemyBattle(arg) {}

HorseRideShootingEnemyBattle::~HorseRideShootingEnemyBattle() = default;

bool HorseRideShootingEnemyBattle::init_(sead::Heap* heap) {
    return ShootingEnemyBattle::init_(heap);
}

void HorseRideShootingEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    ShootingEnemyBattle::enter_(params);

    mTimer.reset(0.0f, 1.0f);
    mOrderState = 0;
    mSavedChildIdx = 0;
    mTrackTimeRand = sead::GlobalRandom::instance()->getU32(*mTrackTimeRand_s);
    mSlowTimeRand = sead::GlobalRandom::instance()->getU32(*mSlowTimeRand_s);
}

void HorseRideShootingEnemyBattle::leave_() {
    ShootingEnemyBattle::leave_();
}

void HorseRideShootingEnemyBattle::changeToChaseOrderChild() {
    mSavedChildIdx = mChildIdx;
    mOrderState = 0;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
    changeChild("追跡指令", &pack);
}

void HorseRideShootingEnemyBattle::changeToSlowOrderChild() {
    mSavedChildIdx = mChildIdx;
    mOrderState = 1;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
    changeChild("減速指令", &pack);
}

void HorseRideShootingEnemyBattle::changeToSavedChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
    changeChild(mSavedChildIdx, &pack);
}

// NON_MATCHING: clang evaluates the time-limit sum and the timer load in a different order, which
// swaps the operands of the comparison; the computed values and the resulting branches are
// identical.
void HorseRideShootingEnemyBattle::calc_() {
    auto* child = getCurrentChild();

    if (!isEnemyTargetRiding(getActor()) && *mSlowTime_s >= 1) {
        mTimer.update();

        const f32 threshold =
            static_cast<f32>(mTrackTimeRand + *mTrackTime_s + *mSlowTime_s + mSlowTimeRand);
        if (mTimer.value > threshold)
            mTimer.reset(mTimer.value - threshold, 1.0f);
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("追跡指令") || isCurrentChild("減速指令")) {
            changeToSavedChild();
            return;
        }
    } else if (child->isChangeable()) {
        if (isEnemyTargetRiding(getActor())) {
            if (mOrderState != 0) {
                mTimer.reset(0.0f, 1.0f);
                changeToChaseOrderChild();
                return;
            }
        } else if (*mSlowTime_s >= 1) {
            const f32 threshold = static_cast<f32>(mTrackTimeRand + *mTrackTime_s);
            if (mTimer.value >= threshold) {
                if (mOrderState != 1) {
                    changeToSlowOrderChild();
                    return;
                }
            } else if (mOrderState != 0) {
                changeToChaseOrderChild();
                return;
            }
        }
    }

    ShootingEnemyBattle::calc_();
}

void HorseRideShootingEnemyBattle::loadParams_() {
    ShootingEnemyBattle::loadParams_();
    getStaticParam(&mTrackTime_s, "TrackTime");
    getStaticParam(&mTrackTimeRand_s, "TrackTimeRand");
    getStaticParam(&mSlowTime_s, "SlowTime");
    getStaticParam(&mSlowTimeRand_s, "SlowTimeRand");
}

}  // namespace uking::ai
