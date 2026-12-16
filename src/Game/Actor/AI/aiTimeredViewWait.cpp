#include "Game/Actor/AI/aiTimeredViewWait.h"

#include <random/seadGlobalRandom.h>

#include "KingSystem/System/Timer.h"

namespace uking::ai {

TimeredViewWait::TimeredViewWait(const InitArg& arg) : ViewWait(arg) {}

bool TimeredViewWait::init_(sead::Heap* heap) {
    return ViewWait::init_(heap);
}

void TimeredViewWait::enter_(ksys::act::ai::InlineParamPack* params) {
    ViewWait::enter_(params);
    const s32 time = *mTime_s;
    const u32 time_rand = *mTimeRand_s;
    mRemainingTime = time + static_cast<s32>(sead::GlobalRandom::instance()->getU32(time_rand));
}

void TimeredViewWait::calc_() {
    ViewWait::calc_();
    ksys::Timer::update(&mRemainingTime, -1.0f);
    if (mRemainingTime <= 0.0f && isChangeable())
        setFinished();
}

void TimeredViewWait::leave_() {
    ViewWait::leave_();
}

void TimeredViewWait::loadParams_() {
    ViewWait::loadParams_();
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
}

}  // namespace uking::ai
