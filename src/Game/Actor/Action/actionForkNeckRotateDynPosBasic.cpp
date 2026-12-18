#include "Game/Actor/Action/actionForkNeckRotateDynPosBasic.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

ForkNeckRotateDynPosBasic::ForkNeckRotateDynPosBasic(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkNeckRotateDynPosBasic::~ForkNeckRotateDynPosBasic() = default;

bool ForkNeckRotateDynPosBasic::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkNeckRotateDynPosBasic::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkNeckRotateDynPosBasic::leave_() {
    uking::ai::clearBoneControlLookAt(getActor());
}

void ForkNeckRotateDynPosBasic::loadParams_() {
    getStaticParam(&mUseSimpleOffset_s, "UseSimpleOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void ForkNeckRotateDynPosBasic::calc_() {
    if (*mUseSimpleOffset_s)
        uking::ai::setBoneControlLookAtPosWithOffset(getActor(), *mTargetPos_d);
    else
        uking::ai::setBoneControlLookAtPos(getActor(), *mTargetPos_d);
}

}  // namespace uking::action
