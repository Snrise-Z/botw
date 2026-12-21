#include "Game/Actor/AI/aiBokoblinArrowBattle.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

// NON_MATCHING: pure codegen difference. The member initialisations are emitted in a different
// order; the resulting object state is identical.
BokoblinArrowBattle::BokoblinArrowBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void BokoblinArrowBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    if (*mIsUpdateNoticeState_s) {
        mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
        mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);
    }

    mBlindlyAttackCount = 0;
    const s32 min_num = *mBlindlyAttackMinNum_s;
    const s32 max_num = *mBlindlyAttackMaxNum_s;
    mBlindlyAttackNum =
        min_num + static_cast<s32>(sead::GlobalRandom::instance()->getU32(max_num - min_num + 1));

    mTargetPos = *mTargetPos_d;
    mTargetPos.y += getEnemyTargetAttentionPos(mActor)->y - getEnemyTargetPos(mActor)->y;

    changeToStandby();
}

void BokoblinArrowBattle::leave_() {
    uking::ai::removeDamageCallbackTiming(mActor, &mDamageCallback);
}

// NON_MATCHING: pure codegen difference. The compiler loads and subtracts the components of the
// target position and of the actor position in a different order, keeps the leave wait timer
// address in a register instead of recomputing it, and picks other registers for the same
// computations; the arithmetic, the comparisons, the calls and the control flow are identical.
void BokoblinArrowBattle::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("離脱")) {
            if (getCurrentChild()->isFinished()) {
                changeToStandby();
                return;
            }
            changeToBowReadyChild();
            return;
        }

        if (isCurrentChild("弓構え")) {
            if (*mIsEndAfterAttack_s) {
                if (getCurrentChild()->isFinished())
                    setFinished();
                else
                    setFailed();
            }

            if (uking::act::isEnemyInCombatStateMaybe(mActor, false) ||
                getEnemyTargetStateMaybe(mActor) == 3) {
                mBlindlyAttackCount = 0;
            } else {
                ++mBlindlyAttackCount;
                if (mBlindlyAttackCount >= mBlindlyAttackNum)
                    setFailed();
            }
            changeToStandby();
            return;
        }
    }

    if (isCurrentChild("待機")) {
        // The target has to be in shooting range, and the height difference at which arrows are
        // shot has to be within the configured range.
        const sead::Vector3f target_pos = *mTargetPos_d;
        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        sead::Vector3f dir = target_pos - actor_pos;
        dir.y = 0.0f;
        const f32 dist = dir.length();
        const f32 height_diff = target_pos.y - actor_pos.y;
        const f32 shoot_dist =
            *mBaseDist_s +
            uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s) * *mShootDistRatio_s +
            *mOutDist_s;

        if (dist >= shoot_dist || height_diff <= *mOutDistVMin_s ||
            height_diff >= *mOutDistVMax_s) {
            setFailed();
            changeToStandby();
            return;
        }

        if (uking::act::isEnemyInCombatStateMaybe(mActor, false) ||
            getEnemyTargetStateMaybe(mActor) == 3) {
            mTargetPos = *mTargetPos_d;
            mTargetPos.y += getEnemyTargetAttentionPos(mActor)->y - getEnemyTargetPos(mActor)->y;
        }
        getCurrentChild()->setDynamicParam(mTargetPos, "TargetPos");

        // Wait for the target to stay close before letting the enemy leave.
        if ((*mTargetPos_d - mActor->getMtx().getTranslation()).length() <= *mLeaveStartDist_s) {
            mLeaveWaitTimer.update();
        } else {
            mLeaveWaitTimer.reset(static_cast<f32>(*mLeaveWaitTime_s));
        }

        mHoldTimer.update();
        if (mHoldTimer.value <= sead::Mathf::epsilon()) {
            mHoldTimer.reset(0.0f);
            // The standby phase only ends once the target has moved away again. The comparison is
            // negated like in the original so that a distance that is not a number also ends the
            // standby phase.
            if (!((*mTargetPos_d - mActor->getMtx().getTranslation()).length() <=
                  *mLeaveStartDist_s)) {
                changeToBowReadyChild();
                return;
            }
        }

        if (mLeaveWaitTimer.value <= sead::Mathf::epsilon())
            changeToLeaveChild();
        return;
    }

    if (isCurrentChild("離脱")) {
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");

        mLeaveTimer.update();

        const f32 dx = mTargetPos_d->x - mActor->getMtx().m[0][3];
        const f32 dz = mTargetPos_d->z - mActor->getMtx().m[2][3];

        if (mLeaveTimer.value <= sead::Mathf::epsilon() ||
            sead::Mathf::sqrt(dx * dx + dz * dz) >= *mLeaveEndDist_s) {
            changeToStandby();
        }
        return;
    }

    if (isCurrentChild("弓構え")) {
        if (getCurrentChild()->isChangeable()) {
            const sead::Vector3f target_pos = *mTargetPos_d;
            const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
            sead::Vector3f dir = target_pos - actor_pos;
            dir.y = 0.0f;
            const f32 dist = dir.length();
            const f32 height_diff = target_pos.y - actor_pos.y;
            const f32 shoot_dist =
                *mBaseDist_s +
                uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s) * *mShootDistRatio_s +
                *mOutDist_s;

            if (dist >= shoot_dist || height_diff <= *mOutDistVMin_s ||
                height_diff >= *mOutDistVMax_s) {
                setFailed();
                changeToStandby();
                return;
            }
        }

        if (uking::act::isEnemyInCombatStateMaybe(mActor, false) ||
            getEnemyTargetStateMaybe(mActor) == 3) {
            mTargetPos = *mTargetPos_d;
            mTargetPos.y += getEnemyTargetAttentionPos(mActor)->y - getEnemyTargetPos(mActor)->y;
        }
        getCurrentChild()->setDynamicParam(mTargetPos, "TargetPos");
        return;
    }
}

// NON_MATCHING: pure codegen difference. The compiler loads the interval parameters, converts
// the random number and stores the timers in a different order and picks other registers for the
// same computations; the values that are computed and stored are identical.
void BokoblinArrowBattle::changeToStandby() {
    uking::ai::removeDamageCallbackTiming(mActor, &mDamageCallback);

    // The interval before the last blindly aimed arrow is shorter.
    const int* interval_s =
        mBlindlyAttackCount == mBlindlyAttackNum - 1 ? mHoldIntervalLast_s : mHoldInterval_s;
    const s32 delay = static_cast<s32>(static_cast<f32>(*interval_s) +
                                       static_cast<f32>(*mHoldIntervalRand_s) *
                                           sead::GlobalRandom::instance()->getF32() * -0.5f) +
                      *mHoldIntervalRand_s;

    mHoldTimer.reset(static_cast<f32>(delay));
    mLeaveWaitTimer.reset(static_cast<f32>(*mLeaveWaitTime_s));

    const sead::Vector3f target_pos = *mTargetPos_d;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("待機", &params);
}

void BokoblinArrowBattle::changeToBowReadyChild() {
    uking::ai::removeDamageCallbackTiming(mActor, &mDamageCallback);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("弓構え", &params);
}

void BokoblinArrowBattle::changeToLeaveChild() {
    uking::ai::addDamageCallback(mActor, 4, &mDamageCallback);
    mLeaveTimer.reset(static_cast<f32>(*mLeaveTime_s));

    const sead::Vector3f target_pos = *mTargetPos_d;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("離脱", &params);
}

bool BokoblinArrowBattle::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void BokoblinArrowBattle::loadParams_() {
    getStaticParam(&mHoldInterval_s, "HoldInterval");
    getStaticParam(&mHoldIntervalLast_s, "HoldIntervalLast");
    getStaticParam(&mHoldIntervalRand_s, "HoldIntervalRand");
    getStaticParam(&mLeaveStartDist_s, "LeaveStartDist");
    getStaticParam(&mLeaveEndDist_s, "LeaveEndDist");
    getStaticParam(&mLeaveWaitTime_s, "LeaveWaitTime");
    getStaticParam(&mLeaveTime_s, "LeaveTime");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mOutDistVMin_s, "OutDistVMin");
    getStaticParam(&mOutDistVMax_s, "OutDistVMax");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLeaveTime_s, "LeaveTime");
    getStaticParam(&mBlindlyAttackMinNum_s, "BlindlyAttackMinNum");
    getStaticParam(&mBlindlyAttackMaxNum_s, "BlindlyAttackMaxNum");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mShootDistRatio_s, "ShootDistRatio");
    getStaticParam(&mIsEndAfterAttack_s, "IsEndAfterAttack");
    getStaticParam(&mIsUpdateNoticeState_s, "IsUpdateNoticeState");
}

}  // namespace uking::ai
