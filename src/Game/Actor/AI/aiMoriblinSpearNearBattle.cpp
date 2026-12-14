#include "Game/Actor/AI/aiMoriblinSpearNearBattle.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

MoriblinSpearNearBattle::MoriblinSpearNearBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void MoriblinSpearNearBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::Reacting)) {
        const sead::Vector3f target = *mTargetPos_d;
        sead::Vector3f dir = target - mActor->getMtx().getTranslation();
        dir.y = 0.0f;
        const f32 distance = dir.length();

        if (distance <= uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s) + *mNearDist_s) {
            const sead::Vector3f target_pos = *mTargetPos_d;
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("後退", &pack);
            return;
        }
    }

    const s32 probability = sead::GlobalRandom::instance()->getU32(100);
    if (probability < *mBackWalkPer_s) {
        const sead::Vector3f target_pos = *mTargetPos_d;
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(target_pos, "TargetPos", -1);
        changeChild("後退", &pack);
    } else if (probability < *mBackWalkPer_s + *mBackStepPer_s) {
        changeToBackStepChild();
    } else {
        const sead::Vector3f target_pos = *mTargetPos_d;
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(target_pos, "TargetPos", -1);
        changeChild("大攻撃", &pack);
    }
}

void MoriblinSpearNearBattle::leave_() {
    ksys::act::ai::Ai::leave_();
}

void MoriblinSpearNearBattle::loadParams_() {
    getStaticParam(&mBackWalkPer_s, "BackWalkPer");
    getStaticParam(&mBackStepPer_s, "BackStepPer");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void MoriblinSpearNearBattle::changeToBackStepChild() {
    const sead::Vector3f target_pos = *mTargetPos_d;
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addInt(100, "AttackPer", -1);
    changeChild("バックステップ", &pack);
}

// NON_MATCHING: pure codegen difference. The compiler places the local InlineParamPack and the
// SafeString temporaries at different stack slots, so every frame-relative access differs. The
// control flow and the called functions are identical.
void MoriblinSpearNearBattle::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("バックステップ") || isCurrentChild("大攻撃")) {
            const sead::Vector3f target = *mTargetPos_d;
            sead::Vector3f dir = target - mActor->getMtx().getTranslation();
            dir.y = 0.0f;
            const f32 distance = dir.length();

            if (distance <=
                uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s) + *mNearDist_s) {
                const sead::Vector3f target_pos = *mTargetPos_d;
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(target_pos, "TargetPos", -1);
                changeChild("後退", &pack);
            } else {
                setFinished();
            }
            return;
        }

        if (isCurrentChild("後退")) {
            if (getCurrentChild()->isFinished())
                setFinished();
            else if (getCurrentChild()->isFailed())
                setFailed();
            return;
        }
    }

    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

bool MoriblinSpearNearBattle::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

// NON_MATCHING: pure codegen difference. The blocks that return true are laid out in a different
// order, so the same comparisons are emitted with the opposite branch polarity, one dead boolean
// is materialised and the frame uses other stack slots. The logic and the return values are
// identical.
bool MoriblinSpearNearBattle::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;

    if (isCurrentChild("後退")) {
        auto* child = getCurrentChild();
        if (child->isFinished())
            return true;
        if (child->isFailed())
            return true;
    }

    if (isCurrentChild("バックステップ") || isCurrentChild("大攻撃")) {
        const sead::Vector3f target = *mTargetPos_d;
        sead::Vector3f dir = target - mActor->getMtx().getTranslation();
        dir.y = 0.0f;
        const f32 distance = dir.length();

        if (distance <= uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s) + *mNearDist_s)
            return false;
        return getCurrentChild()->isFinished();
    }

    return false;
}

}  // namespace uking::ai
