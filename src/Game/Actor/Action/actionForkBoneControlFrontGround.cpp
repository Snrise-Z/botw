#include "Game/Actor/Action/actionForkBoneControlFrontGround.h"

#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkBoneControlFrontGround::ForkBoneControlFrontGround(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkBoneControlFrontGround::~ForkBoneControlFrontGround() = default;

bool ForkBoneControlFrontGround::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkBoneControlFrontGround::enter_(ksys::act::ai::InlineParamPack*) {
    mFlags.set(Flag::Changeable);
}

void ForkBoneControlFrontGround::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkBoneControlFrontGround::loadParams_() {
    getStaticParam(&mTargetOffset_s, "TargetOffset");
}

void ForkBoneControlFrontGround::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: the three independent matrix rows are interleaved differently with the ray
// argument setup. Each row still accumulates X, Y and Z before adding the translation.
void ForkBoneControlFrontGround::getGroundPosBelowTargetOffset(sead::Vector3f* pos, f32 length) {
    sead::Vector3f center = *mTargetOffset_s;
    center.mul(mActor->getMtx());
    const f32 half_length = length * 0.5f;
    const sead::Vector3f start(center.x, center.y + half_length, center.z);
    const sead::Vector3f end(center.x, center.y - half_length, center.z);
    sead::Vector3f hit;
    if (act::rayCastSimple(start, end, &hit, nullptr, nullptr, 0.0f))
        *pos = hit;
    else
        *pos = end;
}

}  // namespace uking::action
