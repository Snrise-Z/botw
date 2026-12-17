#include "Game/Actor/AI/aiWaitAndFaceLeader.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

WaitAndFaceLeader::WaitAndFaceLeader(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WaitAndFaceLeader::~WaitAndFaceLeader() = default;

bool WaitAndFaceLeader::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The compiler assigns the local vectors to different
// floating-point registers and schedules a few independent computations (the squared horizontal
// distance to the leader and the zeroed Y component of the direction) at different points; the
// computed values and the control flow are identical.
void WaitAndFaceLeader::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(mLeaderActor_d, &accessor)) {
        setFailed();
        return;
    }

    sead::Vector3f leader_pos;
    accessor.getActorMtx().getTranslation(leader_pos);
    const sead::Matrix34f& mtx = mActor->getMtx();
    const sead::Vector3f actor_pos = mtx.getTranslation();

    // Horizontal direction from the actor towards the leader.
    sead::Vector3f dir = leader_pos - actor_pos;
    dir.y = 0.0f;
    const f32 dist_sq = ksys::util::sqXZDistance(actor_pos, leader_pos);

    const sead::Vector3f front_dir(mtx(0, 2), mtx(1, 2), mtx(2, 2));
    const f32 dot = front_dir.dot(dir);
    const sead::Vector3f cross = front_dir.cross(dir);
    const f32 angle = sead::Mathf::atan2(cross.length(), dot);

    // Only turn towards the leader once it is far enough away and the actor is not facing it
    // already.
    if (dist_sq >= 9.0f && angle >= *mTurnThreshold_s) {
        // Aim slightly ahead of the leader so the actor keeps facing it while it moves.
        leader_pos += ksys::act::acc::getVelocity(accessor) * 15.0f;
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(leader_pos, "TargetPos", -1);
        changeChild("リーダーを向く", &pack);
    } else {
        changeChild("待機");
    }
}

// NON_MATCHING: pure codegen difference. The compiler assigns the local vectors to different
// floating-point registers and schedules a few independent computations (the squared horizontal
// distance to the leader and the zeroed Y component of the direction) at different points; the
// computed values and the control flow are identical.
void WaitAndFaceLeader::calc_() {
    if (isFailed())
        return;

    if (isCurrentChild("待機")) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (!ksys::act::acquireActor(mLeaderActor_d, &accessor)) {
            setFailed();
            return;
        }

        sead::Vector3f leader_pos;
        accessor.getActorMtx().getTranslation(leader_pos);
        const sead::Matrix34f& mtx = mActor->getMtx();
        const sead::Vector3f actor_pos = mtx.getTranslation();

        // Horizontal direction from the actor towards the leader.
        sead::Vector3f dir = leader_pos - actor_pos;
        dir.y = 0.0f;
        const f32 dist_sq = ksys::util::sqXZDistance(actor_pos, leader_pos);

        const sead::Vector3f front_dir(mtx(0, 2), mtx(1, 2), mtx(2, 2));
        const f32 dot = front_dir.dot(dir);
        const sead::Vector3f cross = front_dir.cross(dir);
        const f32 angle = sead::Mathf::atan2(cross.length(), dot);

        if (dist_sq >= 9.0f && angle >= *mTurnThreshold_s) {
            // Aim slightly ahead of the leader so the actor keeps facing it while it moves.
            leader_pos += ksys::act::acc::getVelocity(accessor) * 15.0f;
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(leader_pos, "TargetPos", -1);
            changeChild("リーダーを向く", &pack);
        }
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        changeChild("待機");
}

void WaitAndFaceLeader::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WaitAndFaceLeader::loadParams_() {
    getStaticParam(&mTurnThreshold_s, "TurnThreshold");
    getDynamicParam(&mLeaderActor_d, "LeaderActor");
}

}  // namespace uking::ai
