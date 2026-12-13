#include "Game/Actor/AI/aiConditionMoveActionSelect.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

ConditionMoveActionSelect::ConditionMoveActionSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ConditionMoveActionSelect::~ConditionMoveActionSelect() = default;

bool ConditionMoveActionSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ConditionMoveActionSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsConditionFailed = false;
    changeChild("条件成功", params);
}

// NON_MATCHING: pure codegen difference. The compiler keeps the line-of-sight result in a
// different form and does not emit the redundant guard the original places at the head of the
// failure branch, so the block layout and the function size differ slightly. The branches taken
// and the behaviour are identical.
void ConditionMoveActionSelect::calc_() {
    bool reachable = true;
    if (*mCheckLineReachable_s) {
        reachable = uking::act::checkNavMeshLineOfSightForCharacterMaybe(nullptr, getActor()->m45(),
                                                                         *mTargetPos_d, 10.0f);
    }

    bool changed = false;
    if (mIsConditionFailed || !reachable) {
        if (isCurrentChild("条件成功")) {
            changeToConditionFailureChild();
            changed = true;
        }
    } else if (isCurrentChild("条件失敗")) {
        changeToConditionSuccessChild();
        changed = true;
    }

    if (!changed) {
        getCurrentChild()->getDynamicParamImpl<sead::Vector3f>(
            mTargetPos_d, "TargetPos",
            &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f,
                                                         ksys::AIDefParamType::Vec3>);
    }

    auto* child = getCurrentChild();
    if (child && (child->isFinished() || child->isFailed())) {
        if (child->isFailed()) {
            if (isCurrentChild("条件失敗")) {
                setFailed();
            } else {
                mIsConditionFailed = true;
                changeToConditionFailureChild();
            }
        } else {
            setFinished();
        }
    }
}

void ConditionMoveActionSelect::changeToConditionSuccessChild() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    if (mTargetActor_d)
        params.addActor(*mTargetActor_d, "TargetActor", -1);
    if (mDistanceKept_d)
        params.addFloat(*mDistanceKept_d, "DistanceKept", -1);
    changeChild("条件成功", &params);
}

void ConditionMoveActionSelect::changeToConditionFailureChild() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    if (mTargetActor_d)
        params.addActor(*mTargetActor_d, "TargetActor", -1);
    if (mDistanceKept_d)
        params.addFloat(*mDistanceKept_d, "DistanceKept", -1);
    changeChild("条件失敗", &params);
}

void ConditionMoveActionSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ConditionMoveActionSelect::loadParams_() {
    getStaticParam(&mCheckLineReachable_s, "CheckLineReachable");
    getDynamicParam(&mDistanceKept_d, "DistanceKept");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
