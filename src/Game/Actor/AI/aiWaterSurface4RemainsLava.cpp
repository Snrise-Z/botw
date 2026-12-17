#include "Game/Actor/AI/aiWaterSurface4RemainsLava.h"

namespace uking::ai {

WaterSurface4RemainsLava::WaterSurface4RemainsLava(const InitArg& arg) : WaterSurface(arg) {}

WaterSurface4RemainsLava::~WaterSurface4RemainsLava() = default;

bool WaterSurface4RemainsLava::init_(sead::Heap* heap) {
    return WaterSurface::init_(heap);
}

void WaterSurface4RemainsLava::enter_(ksys::act::ai::InlineParamPack* params) {
    WaterSurface::enter_(params);
}

void WaterSurface4RemainsLava::calc_() {
    WaterSurface::calc_();
}

void WaterSurface4RemainsLava::initWaterLevelState() {
    mState = State::Idle;
    mWasSignalOn = false;
    changeToWait();
}

// NON_MATCHING: pure codegen difference. The value written back to the "signal was on" member is
// materialised from the boolean that tracks the rising edge instead of from the signal value
// itself; the stored value, the calls and the state transitions are identical.
void WaterSurface4RemainsLava::updateWaterLevelState() {
    const bool is_signal_on = checkLinkTagSignal();
    bool started = false;
    if (!is_signal_on) {
        mWasSignalOn = false;
    } else if (!mWasSignalOn) {
        mWasSignalOn = true;
        started = true;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("待機")) {
            if (mState == State::Restoring)
                mState = State::Idle;
            else if (mState == State::Rising)
                mState = State::Raised;
            changeToWait();
            return;
        }
    }

    if (!started || !isCurrentChild("待機"))
        return;

    if (mState == State::Idle) {
        mState = State::Rising;
        changeToWaterLevelChange();
    } else if (mState == State::Raised) {
        mState = State::Restoring;
        changeToWaterLevelRestore();
    }
}

void WaterSurface4RemainsLava::leave_() {
    WaterSurface::leave_();
}

void WaterSurface4RemainsLava::loadParams_() {
    WaterSurface::loadParams_();
}

}  // namespace uking::ai
