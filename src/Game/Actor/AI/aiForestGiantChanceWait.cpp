#include "Game/Actor/AI/aiForestGiantChanceWait.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

ForestGiantChanceWait::ForestGiantChanceWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ForestGiantChanceWait::~ForestGiantChanceWait() = default;

bool ForestGiantChanceWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The forward-direction dot product is computed with a
// different register allocation and instruction schedule than the original, but the value is the
// same and the same child is selected.
void ForestGiantChanceWait::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsChanceRolled = false;

    const bool should_standby = testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle) ||
                                testRootAiFlag2(ksys::act::ai::RootAiFlag2::Reacting) ||
                                testRootAiFlag2(ksys::act::ai::RootAiFlag2::Guarding);

    bool facing;
    {
        sead::Vector3f front_dir;
        uking::action::getActorFrontOnGravityPlane(&front_dir, mActor);

        sead::Vector3f dir = *mTargetPos_d - mActor->getMtx().getTranslation();
        dir.y = 0.0f;
        dir.normalize();

        facing = front_dir.dot(dir) >= sead::Mathf::cos(*mTurnStartAngle_s);
    }

    if (!facing) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("回転", &pack);
        return;
    }

    if (should_standby)
        changeToStandby(true);
    else
        changeToChanceOrStandby();
}

void ForestGiantChanceWait::changeToChanceOrStandby() {
    if (mIsChanceRolled) {
        changeToStandby(true);
        return;
    }

    mIsChanceRolled = true;

    const s32 roll = sead::GlobalRandom::instance()->getU32(100);
    if (roll > *mChanceRate_s + mChanceCount * *mCorrectRate_s) {
        changeToStandby(false);
        return;
    }

    mChanceCount = mChanceCount - 1 < 0 ? mChanceCount - 1 : 0;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mGlobalNoAtkTimer.rate = 0.0f;

    changeChild("チャンス");
}

void ForestGiantChanceWait::changeToStandby(bool skipCountUp) {
    if (!skipCountUp)
        mChanceCount = mChanceCount >= 0 ? mChanceCount + 1 : 0;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mGlobalNoAtkTimer.rate = -1.0f;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("待機", &pack);
}

// NON_MATCHING: pure codegen difference. The forward-direction dot products use a different
// register allocation, and the current child's virtual calls are reloaded in a different order so
// the function is 4 bytes larger than the original; the calls, values and selected children are
// identical.
void ForestGiantChanceWait::calc_() {
    auto* child = getCurrentChild();

    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed()) {
            setFailed();
            return;
        }

        if (isCurrentChild("チャンス")) {
            changeToStandby(true);
        } else if (isCurrentChild("回転")) {
            changeToChanceOrStandby();
        } else {
            setFinished();
        }
        return;
    }

    if (child->isChangeable()) {
        if (isCurrentChild("チャンス")) {
            bool facing;
            {
                sead::Vector3f front_dir;
                uking::action::getActorFrontOnGravityPlane(&front_dir, mActor);

                sead::Vector3f dir = *mTargetPos_d - mActor->getMtx().getTranslation();
                dir.y = 0.0f;
                dir.normalize();

                facing = front_dir.dot(dir) >= sead::Mathf::cos(*mTurnStartAngle_s);
            }

            if (!facing) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                changeChild("回転", &pack);
                return;
            }
        } else if (isCurrentChild("待機")) {
            bool facing;
            {
                sead::Vector3f front_dir;
                uking::action::getActorFrontOnGravityPlane(&front_dir, mActor);

                sead::Vector3f dir = *mTargetPos_d - mActor->getMtx().getTranslation();
                dir.y = 0.0f;
                dir.normalize();

                facing = front_dir.dot(dir) >= sead::Mathf::cos(*mTurnStartAngle_s);
            }

            if (!facing) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                changeChild("回転", &pack);
                return;
            }
        }
    }

    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void ForestGiantChanceWait::leave_() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mGlobalNoAtkTimer.rate = -1.0f;
}

bool ForestGiantChanceWait::isChangeable() const {
    if (ksys::act::ai::Ai::isChangeable())
        return true;

    auto* child = getCurrentChild();
    if (child->isFinished())
        return true;

    return child->isFailed();
}

void ForestGiantChanceWait::loadParams_() {
    getStaticParam(&mChanceRate_s, "ChanceRate");
    getStaticParam(&mCorrectRate_s, "CorrectRate");
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
