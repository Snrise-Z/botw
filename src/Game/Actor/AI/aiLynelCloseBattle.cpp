#include "Game/Actor/AI/aiLynelCloseBattle.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

LynelCloseBattle::LynelCloseBattle(const InitArg& arg) : EnemyBattle(arg) {}

LynelCloseBattle::~LynelCloseBattle() = default;

bool LynelCloseBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void LynelCloseBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
    *mLynelAIFlags_a |= cFlagCloseBattle;
}

void LynelCloseBattle::leave_() {
    EnemyBattle::leave_();
}

void LynelCloseBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mBackAngleAction_s, "BackAngleAction");
    getStaticParam(&mBackAngle_s, "BackAngle");
    getAITreeVariable(&mLynelAIFlags_a, "LynelAIFlags");
}

void LynelCloseBattle::changeToInitialState(ksys::act::ai::InlineParamPack* params) {
    if ((*mLynelAIFlags_a & cFlagCloseBattle) != 0 &&
        (*mBackAngleAction_s != cBackAngleActionAttack || !isTargetBehind() ||
         EnemyBattle::isTargetInLargeDamage())) {
        EnemyBattle::changeToInitialState(params);
        return;
    }

    resetAttackIntervalTimer();
    changeToBattleAttack();
}

// NON_MATCHING: pure codegen difference. The negated gravity vector is spilled to the stack while
// its length is computed and the fallback up direction is copied through general-purpose
// registers, so several stores and moves are scheduled differently; every call and arithmetic
// operation is the same, and the values computed are identical.
bool LynelCloseBattle::isTargetBehind() const {
    if (*mBackAngle_s <= 0.0f)
        return false;

    const sead::Vector3f* target_pos = getEnemyTargetPos(mActor);

    sead::Vector3f gravity;
    uking::act::getActorGravity(&gravity, mActor);

    sead::Vector3f up = -gravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    sead::Vector3f dir = *target_pos - mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    sead::Vector3f forward = mActor->getMtx().getBase(2);
    ksys::util::projectOnPlane(&forward, forward, up);
    forward.normalize();

    return !(forward.dot(dir) >= sead::Mathf::cos(sead::Mathf::pi() - *mBackAngle_s));
}

void LynelCloseBattle::calc_() {
    EnemyBattle::calc_();

    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed() && child->isChangeable() &&
        *mBackAngleAction_s != cBackAngleActionNone && isCurrentChild("戦闘準備") &&
        isTargetBehind()) {
        if (*mBackAngleAction_s == cBackAngleActionFail)
            setFailed();
        else if (*mBackAngleAction_s == cBackAngleActionAttack)
            changeToBattleAttack();
    }
}

bool LynelCloseBattle::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (!isCurrentChild("戦闘攻撃"))
        return false;
    if (!getCurrentChild()->isFinished())
        return false;
    if (*mBackAngleAction_s == cBackAngleActionFail)
        return !isTargetBehind();
    return true;
}

bool LynelCloseBattle::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    if (getCurrentChild()->isFailed())
        return true;
    if (*mBackAngleAction_s == cBackAngleActionFail) {
        if (isCurrentChild("戦闘攻撃")) {
            if (getCurrentChild()->isFinished())
                return isTargetBehind();
        }
    }
    return false;
}

}  // namespace uking::ai
