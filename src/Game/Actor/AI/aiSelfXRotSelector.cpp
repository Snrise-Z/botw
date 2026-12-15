#include "Game/Actor/AI/aiSelfXRotSelector.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

SelfXRotSelector::SelfXRotSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SelfXRotSelector::~SelfXRotSelector() = default;

bool SelfXRotSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SelfXRotSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    // The actor's own X rotation (pitch) is the sine of the second row's z component of its
    // matrix; clamp the value to the domain of asin so the assertion in sead can never fire.
    const f32 sine = sead::Mathf::clamp(mActor->getMtx().m[1][2], -1.0f, 1.0f);
    const f32 x_rot = sead::Mathf::asin(sine);
    if (sead::Mathf::abs(x_rot) >= *mAngle_s)
        changeChild("以上", params);
    else
        changeChild("未満", params);
}

void SelfXRotSelector::calc_() {}

void SelfXRotSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SelfXRotSelector::loadParams_() {
    getStaticParam(&mAngle_s, "Angle");
}

bool SelfXRotSelector::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool SelfXRotSelector::isFinished() const {
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
