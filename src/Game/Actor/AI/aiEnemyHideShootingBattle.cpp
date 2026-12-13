#include "Game/Actor/AI/aiEnemyHideShootingBattle.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyHideShootingBattle::EnemyHideShootingBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyHideShootingBattle::~EnemyHideShootingBattle() = default;

bool EnemyHideShootingBattle::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool EnemyHideShootingBattle::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void EnemyHideShootingBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    ksys::act::ai::InlineParamPack pack;
    const sead::Vector3f target_pos = *mTargetPos_d;
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("隠れる", &pack);
}

void EnemyHideShootingBattle::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyHideShootingBattle::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("隠れる")) {
            if (!getCurrentChild()->isFinished()) {
                setFailed();
                return;
            }

            mIsInCombat = false;
            mTimer.reset(15.0f);

            ksys::act::ai::InlineParamPack pack;
            const sead::Vector3f target_pos = *mTargetPos_d;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("戦闘", &pack);
            return;
        }

        if (isCurrentChild("戦闘")) {
            if (mIsInCombat) {
                if (getCurrentChild()->isFinished()) {
                    mIsInCombat = false;
                    mTimer.reset(15.0f);

                    ksys::act::ai::InlineParamPack pack;
                    const sead::Vector3f target_pos = *mTargetPos_d;
                    pack.addVec3(target_pos, "TargetPos", -1);
                    changeChild("戦闘", &pack);
                    return;
                }
            } else {
                resetEnemyTarget(getActor());
            }

            setFailed();
        }
        return;
    }

    if (!isCurrentChild("戦闘"))
        return;

    if (!uking::act::isEnemyInCombatStateMaybe(getActor(), true)) {
        mTimer.reset(15.0f);
        return;
    }

    mIsInCombat = true;
    if (getCurrentChild()->isChangeable()) {
        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon())
            setFinished();
    }
}

void EnemyHideShootingBattle::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
