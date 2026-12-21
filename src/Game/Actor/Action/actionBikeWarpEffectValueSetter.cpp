#include "Game/Actor/Action/actionBikeWarpEffectValueSetter.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actMotorcycle.h"

namespace uking::action {

BikeWarpEffectValueSetter::BikeWarpEffectValueSetter(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

BikeWarpEffectValueSetter::~BikeWarpEffectValueSetter() = default;

bool BikeWarpEffectValueSetter::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BikeWarpEffectValueSetter::enter_(ksys::act::ai::InlineParamPack* params) {
    const f32 set_frame = *mSetFrame_d > 0.0f ? *mSetFrame_d : 1.0f;

    mDuration = set_frame;
    mTimer.reset(set_frame, -1.0f);

    updateEffectValue();
}

void BikeWarpEffectValueSetter::leave_() {
    ksys::act::ai::Action::leave_();
}

void BikeWarpEffectValueSetter::loadParams_() {
    getDynamicParam(&mChangeType_d, "ChangeType");
    getDynamicParam(&mSetFrame_d, "SetFrame");
}

void BikeWarpEffectValueSetter::calc_() {
    if (isFinished() || isFailed())
        return;

    mTimer.update();

    updateEffectValue();

    if (mTimer.value <= sead::Mathf::epsilon())
        setFinished();
}

void BikeWarpEffectValueSetter::updateEffectValue() {
    f32 value = sead::Mathf::clamp(mTimer.value / mDuration, 0.0f, 1.0f);

    if (auto* bike = sead::DynamicCast<uking::act::Motorcycle>(mActor)) {
        if (*mChangeType_d != 0)
            bike->setWarpEffectValue(1.0f - value);
        else
            bike->setWarpEffectValue(value);
    }
}

}  // namespace uking::action
