#include "Game/Actor/Action/actionForkTimerBase.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

ForkTimerBase::ForkTimerBase(const InitArg& arg) : Fork(arg) {}

ForkTimerBase::~ForkTimerBase() = default;

bool ForkTimerBase::init_(sead::Heap* heap) {
    return Fork::init_(heap);
}

void ForkTimerBase::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);

    const s32 initial_timer = getInitialTimer();
    if (initial_timer <= 0) {
        mTimer = 0.0f;
        setEndState();
        return;
    }

    mTimer = static_cast<f32>(initial_timer);
}

void ForkTimerBase::leave_() {
    Fork::leave_();
}

void ForkTimerBase::loadParams_() {
    Fork::loadParams_();
}

void ForkTimerBase::calc_() {
    Fork::calc_();

    if (mTimer > 0.0f) {
        ksys::Timer::update(&mTimer, -getTimerRate());
        if (mTimer <= 0.0f)
            setEndState();
    }
}

s32 ForkTimerBase::getInitialTimer() {
    return 0;
}

f32 ForkTimerBase::getTimerRate() const {
    return 1.0f;
}

}  // namespace uking::action

namespace uking::act {

// Defined here (rather than in the as-yet un-decompiled actActorUtil.cpp) so that the slow-motion
// rate stays an external symbol and is loaded through the GOT, as in the original binary.
const f32 cSlowTimeRate = 0.05f;

}  // namespace uking::act
