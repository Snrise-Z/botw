#include "Game/Actor/Action/actionForkSimpleGrab.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkSimpleGrab::ForkSimpleGrab(const InitArg& arg) : ForkGrabBase(arg) {}

ForkSimpleGrab::~ForkSimpleGrab() = default;

bool ForkSimpleGrab::init_(sead::Heap* heap) {
    return ForkGrabBase::init_(heap);
}

void ForkSimpleGrab::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkGrabBase::enter_(params);
}

void ForkSimpleGrab::leave_() {
    ForkGrabBase::leave_();
}

void ForkSimpleGrab::loadParams_() {
    ForkGrabBase::loadParams_();
    getStaticParam(&mCheckRadius_s, "CheckRadius");
}

void ForkSimpleGrab::calc_() {
    ForkGrabBase::calc_();
}

bool ForkSimpleGrab::canGrabTarget() {
    auto* child = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcChild());
    if (!child)
        return false;
    if (act::hasBodyHitFromActor(mActor, child))
        return true;

    const auto offset = mActor->getMtx().getTranslation() - child->getMtx().getTranslation();
    return offset.length() <= *mCheckRadius_s;
}

}  // namespace uking::action
