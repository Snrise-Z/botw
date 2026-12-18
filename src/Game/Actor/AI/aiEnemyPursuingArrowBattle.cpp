#include "Game/Actor/AI/aiEnemyPursuingArrowBattle.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyPursuingArrowBattle::EnemyPursuingArrowBattle(const InitArg& arg)
    : BokoblinArrowBattle(arg), mPursuingAttackTimer(0.0f, 0.0f) {}

EnemyPursuingArrowBattle::~EnemyPursuingArrowBattle() = default;

void EnemyPursuingArrowBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    BokoblinArrowBattle::enter_(params);
}

// NON_MATCHING: pure codegen difference. The three component differences of the squared distance
// to the target are loaded and squared in a different order; the computed distance is identical.
void EnemyPursuingArrowBattle::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("追撃ち")) {
            changeToStandby();
            return;
        }
    }

    if (getCurrentChild()->isChangeable() && isCurrentChild("待機")) {
        if (auto* actor = mActor) {
            if (mPursuingAttackTimer.value <= sead::Mathf::epsilon() &&
                uking::act::isEnemyInCombatStateMaybe(actor, false)) {
                // The enemy has to be close to the target to start pursuing it.
                const f32 dist = (mTargetPos - *mTargetPos_d).length();
                if (!(dist > 5.0f)) {
                    if (canBackSwiftAttack(*mPursuingAttackStartDist_s, *mPursuingAttackStartAng_s,
                                           actor)) {
                        changeToPursuitShotChild();
                        return;
                    }
                }
            }
        }
    }

    BokoblinArrowBattle::calc_();

    // The delay only elapses while the standby child is active, and it stops once it has run out.
    if (!(isCurrentChild("待機") && mPursuingAttackTimer.value <= sead::Mathf::epsilon()))
        return;

    mPursuingAttackTimer.update();
}

void EnemyPursuingArrowBattle::changeToPursuitShotChild() {
    const s32 interval_rand = *mPursuingAttackIntervalRand_s;
    s32 delay = static_cast<s32>(static_cast<f32>(interval_rand) * -0.5f +
                                 static_cast<f32>(*mPursuingAttackInterval_s));
    delay += static_cast<s32>(sead::GlobalRandom::instance()->getU32(interval_rand));
    mPursuingAttackTimer.reset(static_cast<f32>(delay));

    ksys::act::ai::InlineParamPack params;
    params.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("追撃ち", &params);
}

void EnemyPursuingArrowBattle::loadParams_() {
    BokoblinArrowBattle::loadParams_();
    getStaticParam(&mPursuingAttackInterval_s, "PursuingAttackInterval");
    getStaticParam(&mPursuingAttackIntervalRand_s, "PursuingAttackIntervalRand");
    getStaticParam(&mPursuingAttackStartDist_s, "PursuingAttackStartDist");
    getStaticParam(&mPursuingAttackStartAng_s, "PursuingAttackStartAng");
}

}  // namespace uking::ai
