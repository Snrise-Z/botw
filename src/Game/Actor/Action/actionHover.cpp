#include "Game/Actor/Action/actionHover.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

// NON_MATCHING: the two independent zero-initialisation stores of the hover timer are emitted in
// the opposite order. Codegen only.
Hover::Hover(const InitArg& arg) : HoverBase(arg) {}

Hover::~Hover() = default;

bool Hover::init_(sead::Heap* heap) {
    return HoverBase::init_(heap);
}

void Hover::enter_(ksys::act::ai::InlineParamPack* params) {
    HoverBase::enter_(params);

    const f32 time = static_cast<f32>(*mTime_s);
    const f32 time_rand = static_cast<f32>(*mTimeRand_s);
    mTimer.reset(time + time_rand * sead::GlobalRandom::instance()->getF32(), -1.0f);

    if (!mASName_s.isEmpty())
        playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
}

void Hover::leave_() {
    HoverBase::leave_();
}

void Hover::loadParams_() {
    HoverBase::loadParams_();
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mASName_s, "ASName");
}

void Hover::calc_() {
    HoverBase::calc_();

    if (*mTime_s >= 1) {
        if (mTimer.value <= sead::Mathf::epsilon())
            setFinished();
        else
            mTimer.update();
    }
}

}  // namespace uking::action
