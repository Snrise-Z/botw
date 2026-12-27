#include "Game/Actor/Action/actionForkStopWithNavCheck.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

ForkStopWithNavCheck::ForkStopWithNavCheck(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkStopWithNavCheck::~ForkStopWithNavCheck() = default;

bool ForkStopWithNavCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkStopWithNavCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkStopWithNavCheck::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkStopWithNavCheck::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
}

// NON_MATCHING: the last component of the down direction is negated earlier in a different
// register.
void ForkStopWithNavCheck::calc_() {
    const f32 ratio = *mPosReduceRatio_s;
    const f32 nav_ratio = ai::raycastNavMeshAlongVelocityMaybe(mActor);
    act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey,
                                      ratio < nav_ratio ? ratio : nav_ratio);
    act::reduceAngularVelocityByRatio(mActor, *mRotReduceRatio_s);
}

}  // namespace uking::action
