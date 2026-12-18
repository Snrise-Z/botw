#include "Game/Actor/AI/aiGanonBattleOnFloorRoot.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actLastBoss.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

GanonBattleOnFloorRoot::GanonBattleOnFloorRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GanonBattleOnFloorRoot::~GanonBattleOnFloorRoot() = default;

bool GanonBattleOnFloorRoot::init_(sead::Heap* heap) {
    mFloorTimer.reset(900.0f);
    mIsPrevBeam = false;
    return true;
}

void GanonBattleOnFloorRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    // Resuming the countdown that was stopped when the boss left the floor.
    mFloorTimer.reset(mFloorTimer.value);

    // The shock wave attack hands the boss over to the floor battle; answer it with a counter
    // attack right away. The flag is cleared so that this only happens once.
    if (auto* last_boss = sead::DynamicCast<uking::act::LastBoss>(mActor)) {
        if (last_boss->mStateFlags.isOnBit(13)) {
            selectAndChangeToBattleChild(true);
            last_boss->mStateFlags.resetBit(13);
            return;
        }
    }

    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle) || *mIsNoWait_d)
        selectAndChangeToBattleChild(true);
    else
        selectAndChangeToBattleChild(false);
}

bool GanonBattleOnFloorRoot::isFinished() const {
    auto* child = getCurrentChild();
    if (child && (isCurrentChild("近接攻撃") || isCurrentChild("遠距離攻撃")))
        return child->isFinished();

    return ksys::act::ai::ActionBase::isFinished();
}

void GanonBattleOnFloorRoot::selectAndChangeToBattleChild(bool is_counter) {
    if (!uking::act::isPlayerFreeToActMaybe()) {
        ksys::act::ai::InlineParamPack params;
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("待機", &params);
        return;
    }

    // A beam attack is always followed by a near attack, so the beam is not used twice in a row.
    bool is_far_attack = false;
    if (!mIsPrevBeam) {
        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        const f32 dx = actor_pos.x - mTargetPos_d->x;
        const f32 dz = actor_pos.z - mTargetPos_d->z;
        const f32 dist2 = dx * dx + dz * dz;
        const f32 far2 = *mFarAttackDist_s * *mFarAttackDist_s;

        // The far attack is used once the target is out of beam range. While the target is in
        // range but not too close for it, either attack is picked at random.
        is_far_attack = dist2 >= far2;
        if (!is_far_attack && dist2 >= far2 * 0.5f) {
            const s32 percent = static_cast<s32>(
                static_cast<u64>(sead::GlobalRandom::instance()->getU32()) * 100 >> 32);
            is_far_attack = percent < 50;
        }
    }

    if (is_far_attack) {
        mIsPrevBeam = true;
        ksys::act::ai::InlineParamPack params;
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("遠距離攻撃", &params);
    } else {
        ksys::act::ai::InlineParamPack params;
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        params.addBool(is_counter, "IsCounter", -1);
        params.addBool(mIsPrevBeam, "IsPrevBeam", -1);
        changeChild("近接攻撃", &params);
        mIsPrevBeam = false;
    }
}

void GanonBattleOnFloorRoot::calc_() {
    auto* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    child->setDynamicParam(*mTargetPos_d, "TargetPos");

    mFloorTimer.update();
    if (mFloorTimer.value <= sead::Mathf::epsilon()) {
        // The boss has stayed on the floor long enough, so stop the countdown and have the
        // battle root take it onto the wall.
        mFloorTimer.reset(900.0f, 0.0f);
        if (auto* last_boss = sead::DynamicCast<uking::act::LastBoss>(mActor))
            last_boss->mBattleState = uking::act::LastBoss::BattleState::Transition;
    }

    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed())
            mIsPrevBeam = false;

        if (isCurrentChild("待機") || mFloorTimer.value <= sead::Mathf::epsilon()) {
            setFinished();
            return;
        }

        selectAndChangeToBattleChild(false);
    }
}

void GanonBattleOnFloorRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GanonBattleOnFloorRoot::loadParams_() {
    getStaticParam(&mFarAttackDist_s, "FarAttackDist");
    getDynamicParam(&mIsNoWait_d, "IsNoWait");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
