#include "Game/Actor/AI/aiBackStepAndAttack.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::ai {

BackStepAndAttack::BackStepAndAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BackStepAndAttack::~BackStepAndAttack() = default;

bool BackStepAndAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the child parameter pack, the "TargetPos" key and the backstep position are
// assigned to different stack slots than in the original; everything else is identical.
void BackStepAndAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mBackStepCount = 0;
    mTurnCount = 0;

    // Only consider stepping back when the target is already close enough.
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const f32 dx = actor_pos.x - mTargetPos_d->x;
    const f32 dz = actor_pos.z - mTargetPos_d->z;
    sead::Vector3f backstep_pos;
    if (!(dx * dx + dz * dz >= *mNoBackStepRange_s * *mNoBackStepRange_s) &&
        findClearBackStepDir(&backstep_pos)) {
        ++mBackStepCount;
        mTurnCount = 0;

        ksys::act::ai::InlineParamPack child_params;
        child_params.addVec3(backstep_pos, "TargetPos", -1);
        changeChild("バックステップ", &child_params);
        return;
    }

    if (isPosWithinActorFrontAngleOnGravityPlane(*mFrontAngle_s, mTargetPos_d, mActor)) {
        mTurnCount = 0;

        ksys::act::ai::InlineParamPack child_params;
        child_params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("攻撃", &child_params);
        return;
    }

    ++mTurnCount;

    ksys::act::ai::InlineParamPack child_params;
    child_params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("回転", &child_params);
}

// NON_MATCHING: the child parameter packs, the "TargetPos" key and the backstep position are
// assigned to different stack slots than in the original; everything else is identical.
void BackStepAndAttack::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed()) {
            setFailed();
            return;
        }
        // The attack child finished; only the attack itself ends this action.
        if (isCurrentChild("攻撃")) {
            setFinished();
            return;
        }
    } else {
        // Keep the running child pointed at the target. The backstep child keeps using the
        // position that was found when it was entered.
        if (child->isChangeable()) {
            if (isCurrentChild("バックステップ"))
                return;

            getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
        }
        return;
    }

    // Decide what to do next.
    if (*mBackStepMax_s < 0 || mBackStepCount < *mBackStepMax_s) {
        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        const f32 dx = actor_pos.x - mTargetPos_d->x;
        const f32 dz = actor_pos.z - mTargetPos_d->z;
        sead::Vector3f backstep_pos;
        if (!(dx * dx + dz * dz >= *mNoBackStepRange_s * *mNoBackStepRange_s) &&
            findClearBackStepDir(&backstep_pos)) {
            ++mBackStepCount;
            mTurnCount = 0;

            ksys::act::ai::InlineParamPack child_params;
            child_params.addVec3(backstep_pos, "TargetPos", -1);
            changeChild("バックステップ", &child_params);
            return;
        }
    }

    if ((*mTurnRepeatMax_s < 0 || mTurnCount < *mTurnRepeatMax_s) &&
        !isPosWithinActorFrontAngleOnGravityPlane(*mFrontAngle_s, mTargetPos_d, mActor)) {
        ++mTurnCount;

        ksys::act::ai::InlineParamPack child_params;
        child_params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("回転", &child_params);
        return;
    }

    mTurnCount = 0;

    ksys::act::ai::InlineParamPack child_params;
    child_params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("攻撃", &child_params);
}

void BackStepAndAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

void BackStepAndAttack::loadParams_() {
    getStaticParam(&mBackStepMax_s, "BackStepMax");
    getStaticParam(&mTurnRepeatMax_s, "TurnRepeatMax");
    getStaticParam(&mBackStepMinDist_s, "BackStepMinDist");
    getStaticParam(&mBackStepDist_s, "BackStepDist");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mNoBackStepRange_s, "NoBackStepRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool BackStepAndAttack::findClearBackStepDir(sead::Vector3f* pos) {
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    sead::Vector3f dir = actor_pos - *mTargetPos_d;
    dir.normalize();

    // Try to step straight back first, then 45 degrees to either side.
    const f32 angles[] = {0.0f, -sead::Mathf::pi() / 4, sead::Mathf::pi() / 4};
    for (s32 i = 0; i < 3; ++i) {
        sead::Vector3f candidate = dir;
        sead::rotateY(&candidate, angles[i]);
        sead::Vector3f hit_pos;

        if (uking::act::checkNavMeshLineOfSightFromActorAlongDir(
                mActor, candidate, &hit_pos, -1, *mBackStepDist_s, -1.0f, -1.0f, -1.0f)) {
            *pos = hit_pos;
            return true;
        }

        // Even if the line of sight is blocked, stepping back a little is still possible.
        const f32 dx = actor_pos.x - hit_pos.x;
        const f32 dz = actor_pos.z - hit_pos.z;
        if (dx * dx + dz * dz >= *mBackStepMinDist_s * *mBackStepMinDist_s) {
            *pos = hit_pos;
            return true;
        }
    }

    return false;
}

bool BackStepAndAttack::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;

    if (!isCurrentChild("攻撃"))
        return false;

    return getCurrentChild()->isFinished();
}

bool BackStepAndAttack::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;

    return getCurrentChild()->isFailed();
}

}  // namespace uking::ai
