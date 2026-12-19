#include "Game/Actor/Action/actionForkAddCalcScaleMapUnit.h"
#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

ForkAddCalcScaleMapUnit::ForkAddCalcScaleMapUnit(const InitArg& arg) : Fork(arg) {}

ForkAddCalcScaleMapUnit::~ForkAddCalcScaleMapUnit() = default;

bool ForkAddCalcScaleMapUnit::init_(sead::Heap* heap) {
    return Fork::init_(heap);
}

// NON_MATCHING: the two operands of the multiplication that computes the starting scale are
// swapped; every other instruction is identical.
void ForkAddCalcScaleMapUnit::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);

    const f32 scale = mActor->getScale().x;
    mTargetScale = scale;
    mMaxScaleDelta = scale / *mScaleTime_m;
    mMinScaleDelta = sead::Mathf::clamp(scale * *mMinAddScaleRate_s, 0.0f, 1.0f);

    f32 start_scale = *mStartRate_s * scale;
    if (start_scale <= 0.0f) {
        start_scale = 0.0f;
        ksys::VFR::lerp(&start_scale, mTargetScale, *mAddRate_s, mMaxScaleDelta, mMinScaleDelta);
    }

    mActor->getScale().set(start_scale, start_scale, start_scale);
}

void ForkAddCalcScaleMapUnit::leave_() {
    Fork::leave_();
}

void ForkAddCalcScaleMapUnit::loadParams_() {
    Fork::loadParams_();
    getStaticParam(&mStartRate_s, "StartRate");
    getStaticParam(&mAddRate_s, "AddRate");
    getStaticParam(&mMinAddScaleRate_s, "MinAddScaleRate");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
}

void ForkAddCalcScaleMapUnit::calc_() {
    Fork::calc_();

    f32 scale = mActor->getScale().x;
    if (scale == mTargetScale) {
        setEndState();
        return;
    }

    ksys::VFR::lerp(&scale, mTargetScale, *mAddRate_s, mMaxScaleDelta, mMinScaleDelta);
    mActor->getScale().set(scale, scale, scale);
}

}  // namespace uking::action
