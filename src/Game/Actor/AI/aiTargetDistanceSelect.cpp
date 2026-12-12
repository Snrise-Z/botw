#include "Game/Actor/AI/aiTargetDistanceSelect.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetDistanceSelect::TargetDistanceSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetDistanceSelect::~TargetDistanceSelect() = default;

bool TargetDistanceSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool TargetDistanceSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

bool TargetDistanceSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetDistanceSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (getTargetDistanceSq() <= *mBoundaryDistance_s * *mBoundaryDistance_s)
        changeToInside();
    else
        changeToOutside();
}

// NON_MATCHING: pure codegen difference. The compiler schedules the virtual dispatch for the
// second isFinished() check differently: it hoists the vtable lookup above the failed() branch
// instead of reloading it on the taken path. The control flow and behaviour are identical.
void TargetDistanceSelect::calc_() {
    f32 threshold = *mBoundaryDistance_s;
    if (isCurrentChild("内側"))
        threshold += *mOverlapDistance_s;
    else if (isCurrentChild("外側"))
        threshold -= *mOverlapDistance_s;

    const f32 dist_sq = getTargetDistanceSq();
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            setFinished();
        else
            setFailed();
    } else if (child->isChangeable()) {
        if (dist_sq <= threshold * threshold) {
            if (!isCurrentChild("内側"))
                changeToInside();
        } else {
            if (!isCurrentChild("外側"))
                changeToOutside();
        }
    }

    if (*mIsUpdateTarget_s)
        child->getDynamicParamImpl<sead::Vector3f>(
            mTargetPos_d, "TargetPos",
            &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f,
                                                         ksys::AIDefParamType::Vec3>);
}

void TargetDistanceSelect::changeToInside() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(*mTargetPos_d, "MoveAwayFromPos", -1);
    changeChild("内側", &params);
}

void TargetDistanceSelect::changeToOutside() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(*mTargetPos_d, "MoveAwayFromPos", -1);
    changeChild("外側", &params);
}

void TargetDistanceSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetDistanceSelect::loadParams_() {
    getStaticParam(&mBoundaryDistance_s, "BoundaryDistance");
    getStaticParam(&mOverlapDistance_s, "OverlapDistance");
    getStaticParam(&mIsUpdateTarget_s, "IsUpdateTarget");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

f32 TargetDistanceSelect::getTargetDistanceSq() const {
    return (mActor->getMtx().getTranslation() - *mTargetPos_d).squaredLength();
}

}  // namespace uking::ai
