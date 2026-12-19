#include "Game/Actor/Action/actionForkAlwayForceGetUpVelocityDir.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkAlwayForceGetUpVelocityDir::ForkAlwayForceGetUpVelocityDir(const InitArg& arg)
    : ForkAlwaysForceGetUp(arg) {}

ForkAlwayForceGetUpVelocityDir::~ForkAlwayForceGetUpVelocityDir() = default;

bool ForkAlwayForceGetUpVelocityDir::init_(sead::Heap* heap) {
    return ForkAlwaysForceGetUp::init_(heap);
}

void ForkAlwayForceGetUpVelocityDir::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkAlwaysForceGetUp::enter_(params);
}

void ForkAlwayForceGetUpVelocityDir::leave_() {
    ForkAlwaysForceGetUp::leave_();
}

void ForkAlwayForceGetUpVelocityDir::loadParams_() {
    ForkAlwaysForceGetUp::loadParams_();
}

void ForkAlwayForceGetUpVelocityDir::calc_() {
    ForkAlwaysForceGetUp::calc_();
}

void ForkAlwayForceGetUpVelocityDir::calcGetUpDir(sead::Vector3f* out) {
    sead::Vector3f dir = mActor->getVelocity();
    dir.y = 0.0f;
    dir.normalize();

    // The horizontal velocity direction is only usable if it is not zero and not almost straight
    // up (the threshold is the cosine of a one degree angle); the base implementation computes
    // the direction for those cases.
    if ((dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) ||
        dir.dot(sead::Vector3f::ey) > 0.9998477f) {
        ForkAlwaysForceGetUp::calcGetUpDir(out);
        return;
    }

    *out = dir;
}

}  // namespace uking::action
