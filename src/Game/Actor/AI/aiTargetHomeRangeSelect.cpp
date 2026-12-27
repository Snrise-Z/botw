#include "Game/Actor/AI/aiTargetHomeRangeSelect.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

TargetHomeRangeSelect::TargetHomeRangeSelect(const InitArg& arg) : NewRangeSelect(arg) {}

TargetHomeRangeSelect::~TargetHomeRangeSelect() = default;

bool TargetHomeRangeSelect::init_(sead::Heap* heap) {
    return NewRangeSelect::init_(heap);
}

void TargetHomeRangeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    NewRangeSelect::enter_(params);
}

void TargetHomeRangeSelect::leave_() {
    NewRangeSelect::leave_();
}

void TargetHomeRangeSelect::loadParams_() {
    NewRangeSelect::loadParams_();
}

f32 TargetHomeRangeSelect::getDistance() {
    sead::Vector3f home;
    mActor->getHomePos(&home);
    const auto delta = home - mActor->getMtx().getTranslation();
    return sead::Mathf::sqrt(delta.x * delta.x + delta.z * delta.z);
}

}  // namespace uking::ai
