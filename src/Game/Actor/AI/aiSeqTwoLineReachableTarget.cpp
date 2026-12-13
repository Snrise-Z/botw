#include "Game/Actor/AI/aiSeqTwoLineReachableTarget.h"

#include "Game/Actor/actActorUtil.h"

namespace uking::ai {

SeqTwoLineReachableTarget::SeqTwoLineReachableTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SeqTwoLineReachableTarget::~SeqTwoLineReachableTarget() = default;

bool SeqTwoLineReachableTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SeqTwoLineReachableTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToFirstAction(params);
}

// NON_MATCHING: instruction scheduling only. The original hoists the child's vtable pointer load
// for the short-circuited isFailed() call above the preceding branch; clang schedules it after.
void SeqTwoLineReachableTarget::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed()) {
            setFailed();
            return;
        }
        if (isCurrentChild("先行動")) {
            if ((*mReachableCheckType1_s == 0 || *mReachableCheckType1_s == 2) &&
                !uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, getTargetPos(),
                                                                        nullptr, -1)) {
                setFailed();
                return;
            }
            changeToSecondAction();
            return;
        }
        if ((*mReachableCheckType2_s == 0 || *mReachableCheckType2_s == 2) &&
            !uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, getTargetPos(), nullptr,
                                                                    -1)) {
            setFailed();
            return;
        }
        setFinished();
        return;
    }

    if (!child->isChangeable())
        return;

    if (isCurrentChild("先行動")) {
        if (*mReachableCheckType1_s != 0)
            return;
    } else if (*mReachableCheckType2_s != 0) {
        return;
    }

    if (!uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, getTargetPos(), nullptr,
                                                                -1))
        setFailed();
}

void SeqTwoLineReachableTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SeqTwoLineReachableTarget::loadParams_() {
    getStaticParam(&mReachableCheckType1_s, "ReachableCheckType1");
    getStaticParam(&mReachableCheckType2_s, "ReachableCheckType2");
}

// Only used through SeqTwoLineReachableTargetAction, which overrides this.
sead::Vector3f* SeqTwoLineReachableTarget::getTargetPos() {
    return nullptr;
}

void SeqTwoLineReachableTarget::changeToFirstAction(ksys::act::ai::InlineParamPack* params) {
    changeChild("先行動", params);
}

void SeqTwoLineReachableTarget::changeToSecondAction() {
    changeChild("後行動");
}

}  // namespace uking::ai
