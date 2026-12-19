#include "Game/Actor/AI/aiLeaveFromTarget.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LeaveFromTarget::LeaveFromTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LeaveFromTarget::~LeaveFromTarget() = default;

// NON_MATCHING: the logic is identical; the compiler loads the components of the actor and target
// positions in a different order and writes the intermediate position to its stack slot as it is
// built instead of keeping it in registers until the nav mesh query.
void LeaveFromTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    bool is_reachable = false;
    if (getActor()) {
        sead::Vector3f pos;
        getActor()->getMtx().getTranslation(pos);
        sead::Vector3f dir(pos.x - mTargetPos_d->x, 0.0f, pos.z - mTargetPos_d->z);
        dir.normalize();
        pos += dir * *mLeaveDist_s;

        is_reachable = uking::act::checkNavMeshLineOfSightFromActorToPosMaybe(
            -1.0f, -1.0f, getActor(), pos, nullptr, -1);
    }

    if (is_reachable) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("後ずさり", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("逃走", &pack);
    }
}

// NON_MATCHING: the logic is identical; as in enter_ the position components are loaded in a
// different order and the intermediate position is written to its stack slot earlier.
void LeaveFromTarget::calc_() {
    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed()) {
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
        return;
    }

    if (getActor()) {
        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        const f32 dx = actor_pos.x - mTargetPos_d->x;
        const f32 dz = actor_pos.z - mTargetPos_d->z;
        if (sead::Mathf::sqrt(dx * dx + dz * dz) >= *mLeaveDist_s) {
            setFinished();
            return;
        }
    }

    bool is_reachable = false;
    if (getActor()) {
        sead::Vector3f pos;
        getActor()->getMtx().getTranslation(pos);
        sead::Vector3f dir(pos.x - mTargetPos_d->x, 0.0f, pos.z - mTargetPos_d->z);
        dir.normalize();
        pos += dir * *mLeaveDist_s;

        is_reachable = uking::act::checkNavMeshLineOfSightFromActorToPosMaybe(
            -1.0f, -1.0f, getActor(), pos, nullptr, -1);
    }

    if (is_reachable) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("後ずさり", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("逃走", &pack);
    }
}

void LeaveFromTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LeaveFromTarget::loadParams_() {
    getStaticParam(&mLeaveDist_s, "LeaveDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
