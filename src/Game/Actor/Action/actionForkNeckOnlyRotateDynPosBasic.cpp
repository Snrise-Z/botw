#include "Game/Actor/Action/actionForkNeckOnlyRotateDynPosBasic.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

ForkNeckOnlyRotateDynPosBasic::ForkNeckOnlyRotateDynPosBasic(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkNeckOnlyRotateDynPosBasic::~ForkNeckOnlyRotateDynPosBasic() = default;

bool ForkNeckOnlyRotateDynPosBasic::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkNeckOnlyRotateDynPosBasic::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkNeckOnlyRotateDynPosBasic::leave_() {
    uking::ai::clearBoneControlNeckOnlyLookAtMaybe(getActor());
}

void ForkNeckOnlyRotateDynPosBasic::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void ForkNeckOnlyRotateDynPosBasic::calc_() {
    uking::ai::setBoneControlNeckOnlyLookAtPosWithOffsetMaybe(getActor(), *mTargetPos_d);
}

}  // namespace uking::action
