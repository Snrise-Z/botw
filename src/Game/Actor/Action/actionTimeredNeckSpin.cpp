#include "Game/Actor/Action/actionTimeredNeckSpin.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/System/Timer.h"

namespace uking::action {

TimeredNeckSpin::TimeredNeckSpin(const InitArg& arg) : NeckSpin(arg) {}

TimeredNeckSpin::~TimeredNeckSpin() = default;

void TimeredNeckSpin::enter_(ksys::act::ai::InlineParamPack* params) {
    NeckSpin::enter_(params);
    mTimer.value = mTimer.previous_value = *mTime_s;
    mTimer.rate = -1.0f;
    mSpinSpeedVFR.value = mSpinSpeedVFR.prev_value = *mInitSpinSpeed_s / 30.0f;
}

void TimeredNeckSpin::leave_() {
    NeckSpin::leave_();
}

void TimeredNeckSpin::loadParams_() {
    NeckSpin::loadParams_();
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mSpinSpeedRatio_s, "SpinSpeedRatio");
    getStaticParam(&mInitSpinSpeed_s, "InitSpinSpeed");
}

void TimeredNeckSpin::calc_() {
    mSpinSpeedVFR.lerp(*mSpinSpeed_s / 30.0f, *mSpinSpeedRatio_s);
    mSpinSpeedVFR.updateStats();
    NeckSpin::calc_();
    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon())
        setFinished();
}

f32 TimeredNeckSpin::getSpinSpeed() const {
    return mSpinSpeedVFR.mean;
}

}  // namespace uking::action
