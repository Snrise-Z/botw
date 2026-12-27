#include "Game/Actor/Action/actionForkCapsuleWindFollow.h"

namespace uking::action {

ForkCapsuleWindFollow::ForkCapsuleWindFollow(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkCapsuleWindFollow::~ForkCapsuleWindFollow() {
    mWindCapsule.deinit(false);
}

bool ForkCapsuleWindFollow::init_(sead::Heap* heap) {
    mWindCapsule.init(heap);
    return true;
}

void ForkCapsuleWindFollow::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ForkCapsuleWindFollow::leave_() {
    mWindCapsule.deinit(false);
}

void ForkCapsuleWindFollow::loadParams_() {
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mLength_s, "Length");
    getStaticParam(&mDir_s, "Dir");
}

void ForkCapsuleWindFollow::calc_() {
    ksys::act::ai::Action::calc_();
}

bool ForkCapsuleWindFollow::hasUpdateForPreDeleteCb() {
    return true;
}

bool ForkCapsuleWindFollow::updateForPreDelete() {
    return mWindCapsule.updateForPreDelete();
}

}  // namespace uking::action
