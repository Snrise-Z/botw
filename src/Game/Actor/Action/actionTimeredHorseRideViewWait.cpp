#include "Game/Actor/Action/actionTimeredHorseRideViewWait.h"

#include <random/seadGlobalRandom.h>

#include "KingSystem/System/Timer.h"

namespace uking::action {

TimeredHorseRideViewWait::TimeredHorseRideViewWait(const InitArg& arg) : HorseRideViewWait(arg) {}

TimeredHorseRideViewWait::~TimeredHorseRideViewWait() = default;

bool TimeredHorseRideViewWait::init_(sead::Heap* heap) {
    return HorseRideViewWait::init_(heap);
}

// NON_MATCHING: the compiler schedules the independent loads of the global random instance and
// the Time/TimeRand parameters in a different order; the logic is identical.
void TimeredHorseRideViewWait::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideViewWait::enter_(params);
    mTimer = *mTime_s + static_cast<s32>(sead::GlobalRandom::instance()->getU32(*mTimeRand_s));
}

void TimeredHorseRideViewWait::leave_() {
    HorseRideViewWait::leave_();
}

void TimeredHorseRideViewWait::loadParams_() {
    HorseRideViewWait::loadParams_();
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
}

void TimeredHorseRideViewWait::calc_() {
    HorseRideViewWait::calc_();
    ksys::Timer::update(&mTimer, -1.0f);
    if (mTimer <= 0.0f)
        setFinished();
}

}  // namespace uking::action
