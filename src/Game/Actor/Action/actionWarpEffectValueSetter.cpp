#include "Game/Actor/Action/actionWarpEffectValueSetter.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

WarpEffectValueSetter::WarpEffectValueSetter(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WarpEffectValueSetter::~WarpEffectValueSetter() = default;

bool WarpEffectValueSetter::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WarpEffectValueSetter::enter_(ksys::act::ai::InlineParamPack* params) {
    const f32 set_frame = *mSetFrame_d > 0.0f ? *mSetFrame_d : 1.0f;

    mDuration = set_frame;
    mTimer.reset(set_frame, -1.0f);

    const f32 value = sead::Mathf::clamp(mTimer.value / mDuration, 0.0f, 1.0f);

    if (mActor) {
        if (*mChangeType_d != 0)
            mActor->setModelEffectAmount(1.0f - value);
        else
            mActor->setModelEffectAmount(value);
    }
}

void WarpEffectValueSetter::leave_() {
    ksys::act::ai::Action::leave_();
}

void WarpEffectValueSetter::loadParams_() {
    getDynamicParam(&mChangeType_d, "ChangeType");
    getDynamicParam(&mSetFrame_d, "SetFrame");
}

void WarpEffectValueSetter::calc_() {
    if (isFinished() || isFailed())
        return;

    mTimer.update();

    const f32 value = sead::Mathf::clamp(mTimer.value / mDuration, 0.0f, 1.0f);

    if (mActor) {
        if (*mChangeType_d != 0)
            mActor->setModelEffectAmount(1.0f - value);
        else
            mActor->setModelEffectAmount(value);
    }

    if (mTimer.value <= sead::Mathf::epsilon())
        setFinished();
}

}  // namespace uking::action
