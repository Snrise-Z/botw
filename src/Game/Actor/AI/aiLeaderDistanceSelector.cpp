#include "Game/Actor/AI/aiLeaderDistanceSelector.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LeaderDistanceSelector::LeaderDistanceSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LeaderDistanceSelector::~LeaderDistanceSelector() = default;

bool LeaderDistanceSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LeaderDistanceSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToInsideChild();
}

void LeaderDistanceSelector::calc_() {
    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            setFinished();
        else
            setFailed();
        return;
    }

    sead::Vector3f leader_pos;
    sead::Vector3f actor_pos;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mLeaderActor_d, &accessor);
        leader_pos = accessor.getActorMtx().getTranslation();
        actor_pos = mActor->getMtx().getTranslation();
    }

    if (child->isChangeable() && (actor_pos - leader_pos).squaredLength() >= mBoundaryDistanceSq) {
        if (!isCurrentChild("外側"))
            changeToOutsideChild();
    }
}

void LeaderDistanceSelector::changeToInsideChild() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mLeaderActor_d, &accessor);
    sead::Vector3f leader_pos;
    accessor.getActorMtx().getTranslation(leader_pos);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(leader_pos, "TargetPos", -1);
    params.addFloat(*mBoundaryDistance_s, "KeepTargetRange", -1);
    changeChild("内側", &params);
}

void LeaderDistanceSelector::changeToOutsideChild() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mLeaderActor_d, &accessor);
    sead::Vector3f leader_pos;
    accessor.getActorMtx().getTranslation(leader_pos);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(leader_pos, "TargetPos", -1);
    changeChild("外側", &params);
}

void LeaderDistanceSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LeaderDistanceSelector::loadParams_() {
    if (getStaticParam(&mBoundaryDistance_s, "BoundaryDistance"))
        mBoundaryDistanceSq = *mBoundaryDistance_s * *mBoundaryDistance_s;
    if (getStaticParam(&mOverlapDistance_s, "OverlapDistance"))
        mOverlapDistanceSq = *mOverlapDistance_s * *mOverlapDistance_s;
    getDynamicParam(&mLeaderActor_d, "LeaderActor");
}

}  // namespace uking::ai
