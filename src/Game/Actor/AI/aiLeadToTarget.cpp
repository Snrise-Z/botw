#include "Game/Actor/AI/aiLeadToTarget.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

LeadToTarget::LeadToTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {
    mTimer.rate = -1.0f;
    mSuccessRadiusSq = -1.0f;
    mWaitDistanceSq = -1.0f;
    mResumeLeadDistanceSq = -1.0f;
    mOkPathFailRangeSq = -1.0f;
    mWaitFlag = false;
}

LeadToTarget::~LeadToTarget() = default;

bool LeadToTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LeadToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mWaitFlag = false;
    mTimer.previous_value = mTimer.value = 0.0f;
    changeToLead();
}

void LeadToTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LeadToTarget::changeToLead() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(mLeaderActor_d, &accessor)) {
        if (ksys::act::isRidingActor(&accessor))
            changeChild("誘導(騎乗)", &pack);
        else
            changeChild("誘導", &pack);
    }
}

void LeadToTarget::changeToStandbyChild() {
    if (isCurrentChild("待機"))
        return;

    ksys::act::ai::InlineParamPack pack;
    pack.addActor(*mLeaderActor_d, "LeaderActor", -1);
    changeChild("待機", &pack);
}

// NON_MATCHING: clang places the local temporaries and basic blocks at different offsets than the
// original and emits the equivalent floating point condition encodings (e.g. b.gt instead of b.hi
// for the timer comparison); those two forms only differ for NaN inputs.
void LeadToTarget::calc_() {
    if (isCurrentChild("待機")) {
        if (ksys::phys::NavMeshCharacter* navmesh = getActor()->getNavMeshCharacter()) {
            // 3 = the navmesh path failed.
            if (navmesh->getState() == 3) {
                const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
                const sead::Vector3f target_pos = *mTargetPos_d;
                const f32 dist2 = ksys::util::sqXZDistance(actor_pos, target_pos);
                if (dist2 > mOkPathFailRangeSq) {
                    setFailed();
                    return;
                }
            }
        }

        if (mWaitFlag) {
            mTimer.update();
            if (mTimer.value > sead::Mathf::epsilon())
                return;
            setFinished();
            return;
        }

        if (!isFinished() && !isFailed()) {
            bool should_lead = false;
            {
                ksys::act::ActorLinkConstDataAccess accessor;
                if (ksys::act::acquireActor(mLeaderActor_d, &accessor)) {
                    const sead::Vector3f leader_pos = accessor.getActorMtx().getTranslation();
                    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
                    const f32 dist2 = ksys::util::sqXZDistance(actor_pos, leader_pos);
                    should_lead = dist2 <= mResumeLeadDistanceSq;
                }
            }

            if (!should_lead && *mDontWaitIfLeaderIsAhead_s) {
                ksys::act::ActorLinkConstDataAccess accessor;
                if (ksys::act::acquireActor(mLeaderActor_d, &accessor)) {
                    const sead::Vector3f leader_pos = accessor.getActorMtx().getTranslation();
                    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
                    const sead::Vector3f target_pos = *mTargetPos_d;
                    const f32 leader_to_target = ksys::util::sqXZDistance(target_pos, leader_pos);
                    const f32 self_to_target = ksys::util::sqXZDistance(target_pos, actor_pos);
                    should_lead = leader_to_target < self_to_target - 625.0f;
                }
            }

            if (should_lead)
                changeToLead();
        }
    } else if (isCurrentChild("誘導") || isCurrentChild("誘導(騎乗)")) {
        bool leader_is_far = false;
        {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (ksys::act::acquireActor(mLeaderActor_d, &accessor)) {
                const sead::Vector3f leader_pos = accessor.getActorMtx().getTranslation();
                const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
                const f32 dist2 = ksys::util::sqXZDistance(actor_pos, leader_pos);
                leader_is_far = dist2 >= mWaitDistanceSq;
            }
        }

        if (!leader_is_far) {
            const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
            const sead::Vector3f target_pos = *mTargetPos_d;
            const f32 dist2 = ksys::util::sqXZDistance(actor_pos, target_pos);
            if (dist2 <= mSuccessRadiusSq) {
                mTimer.previous_value = mTimer.value = *mWaitFramesAfterArrive_s;
                mWaitFlag = true;
                changeToStandbyChild();
            }
        } else {
            bool should_standby = true;
            if (*mDontWaitIfLeaderIsAhead_s) {
                ksys::act::ActorLinkConstDataAccess accessor;
                if (ksys::act::acquireActor(mLeaderActor_d, &accessor)) {
                    const sead::Vector3f leader_pos = accessor.getActorMtx().getTranslation();
                    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
                    const sead::Vector3f target_pos = *mTargetPos_d;
                    const f32 leader_to_target = ksys::util::sqXZDistance(target_pos, leader_pos);
                    const f32 self_to_target = ksys::util::sqXZDistance(target_pos, actor_pos);
                    should_standby = leader_to_target >= self_to_target + 1250.0f;
                }
            }

            if (should_standby)
                changeToStandbyChild();
        }
    }

    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return;

    if (!isCurrentChild("誘導") && !isCurrentChild("誘導(騎乗)"))
        return;

    if (isFinished() || isFailed())
        return;

    if (child->isFinished()) {
        mTimer.previous_value = mTimer.value = *mWaitFramesAfterArrive_s;
        mWaitFlag = true;
    } else if (child->isFailed()) {
        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        const sead::Vector3f target_pos = *mTargetPos_d;
        const f32 dist2 = ksys::util::sqXZDistance(actor_pos, target_pos);
        if (dist2 > mOkPathFailRangeSq) {
            setFailed();
        } else {
            mTimer.previous_value = mTimer.value = *mWaitFramesAfterArrive_s;
            mWaitFlag = true;
        }
    }

    changeToStandbyChild();
}

void LeadToTarget::loadParams_() {
    if (getStaticParam(&mSuccessRadius_s, "SuccessRadius"))
        mSuccessRadiusSq = *mSuccessRadius_s * *mSuccessRadius_s;
    if (getStaticParam(&mWaitDistance_s, "WaitDistance"))
        mWaitDistanceSq = *mWaitDistance_s * *mWaitDistance_s;
    if (getStaticParam(&mResumeLeadDistance_s, "ResumeLeadDistance"))
        mResumeLeadDistanceSq = *mResumeLeadDistance_s * *mResumeLeadDistance_s;
    if (getStaticParam(&mOkPathFailRange_s, "OkPathFailRange"))
        mOkPathFailRangeSq = *mOkPathFailRange_s * *mOkPathFailRange_s;
    getStaticParam(&mDontWaitIfLeaderIsAhead_s, "DontWaitIfLeaderIsAhead");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mLeaderActor_d, "LeaderActor");
    getStaticParam(&mWaitFramesAfterArrive_s, "WaitFramesAfterArrive");
}

}  // namespace uking::ai
