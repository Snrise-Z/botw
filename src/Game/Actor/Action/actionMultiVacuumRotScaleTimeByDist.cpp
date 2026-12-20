#include "Game/Actor/Action/actionMultiVacuumRotScaleTimeByDist.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

MultiVacuumRotScaleTimeByDist::MultiVacuumRotScaleTimeByDist(const InitArg& arg)
    : MultiVacuumRotBase(arg) {}

MultiVacuumRotScaleTimeByDist::~MultiVacuumRotScaleTimeByDist() = default;

bool MultiVacuumRotScaleTimeByDist::init_(sead::Heap* heap) {
    return MultiVacuumRotBase::init_(heap);
}

void MultiVacuumRotScaleTimeByDist::enter_(ksys::act::ai::InlineParamPack* params) {
    MultiVacuumRotBase::enter_(params);

    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    const f32 dist = (pos - *mTargetPos_d).length();
    if (dist < *mMaxTimeDist_s)
        mTime = static_cast<s32>(dist * mTime / *mMaxTimeDist_s);
}

void MultiVacuumRotScaleTimeByDist::leave_() {
    MultiVacuumRotBase::leave_();
}

void MultiVacuumRotScaleTimeByDist::loadParams_() {
    MultiVacuumRotBase::loadParams_();
    getStaticParam(&mMaxTimeDist_s, "MaxTimeDist");
}

void MultiVacuumRotScaleTimeByDist::calc_() {
    MultiVacuumRotBase::calc_();
}

}  // namespace uking::action
