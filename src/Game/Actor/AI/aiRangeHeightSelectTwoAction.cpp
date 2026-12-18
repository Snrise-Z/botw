#include "Game/Actor/AI/aiRangeHeightSelectTwoAction.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

RangeHeightSelectTwoAction::RangeHeightSelectTwoAction(const InitArg& arg)
    : RangeSelectTwoAction(arg) {}

RangeHeightSelectTwoAction::~RangeHeightSelectTwoAction() = default;

bool RangeHeightSelectTwoAction::init_(sead::Heap* heap) {
    return RangeSelectTwoAction::init_(heap);
}

void RangeHeightSelectTwoAction::enter_(ksys::act::ai::InlineParamPack* params) {
    RangeSelectTwoAction::enter_(params);
}

void RangeHeightSelectTwoAction::calc_() {
    RangeSelectTwoAction::calc_();
}

void RangeHeightSelectTwoAction::leave_() {
    RangeSelectTwoAction::leave_();
}

void RangeHeightSelectTwoAction::loadParams_() {
    RangeSelectTwoAction::loadParams_();
    getStaticParam(&mMaxY_s, "MaxY");
    getStaticParam(&mMinY_s, "MinY");
}

bool RangeHeightSelectTwoAction::isFarFromTarget() const {
    const f32 actor_y = mActor->getMtx().getTranslation().y;
    const f32 dist_y = mTargetPos_d->y - actor_y;
    if (*mMinY_s > dist_y)
        return true;
    if (dist_y > *mMaxY_s)
        return true;
    return RangeSelectTwoAction::isFarFromTarget();
}

}  // namespace uking::ai
