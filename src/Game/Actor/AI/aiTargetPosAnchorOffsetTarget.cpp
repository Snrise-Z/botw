#include "Game/Actor/AI/aiTargetPosAnchorOffsetTarget.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

TargetPosAnchorOffsetTarget::TargetPosAnchorOffsetTarget(const InitArg& arg)
    : TargetActorPos(arg) {}

// NON_MATCHING: pure codegen difference. The original emits the vtable update that installs the
// derived class's vtable before running the destructor chain; for this empty destructor the
// compiler folds that update away and tail-calls the base destructor directly.
TargetPosAnchorOffsetTarget::~TargetPosAnchorOffsetTarget() = default;

bool TargetPosAnchorOffsetTarget::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetPosAnchorOffsetTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetPosAnchorOffsetTarget::calc_() {
    TargetActorPos::calc_();
}

void TargetPosAnchorOffsetTarget::leave_() {
    TargetActorPos::leave_();
}

void TargetPosAnchorOffsetTarget::loadParams_() {
    TargetActorPos::loadParams_();
    getStaticParam(&mDist_s, "Dist");
    getStaticParam(&mAnchorName_s, "AnchorName");
}

void TargetPosAnchorOffsetTarget::getTargetPos(sead::Vector3f* pos) const {
    calcAnchorOffsetTargetPos(pos, mActor, mAnchorName_s, *mDist_s);
}

}  // namespace uking::ai
