#include "Game/Actor/Action/actionTimeredPreJumpAttack.h"

#include <random/seadGlobalRandom.h>

#include "KingSystem/System/Timer.h"

namespace uking::action {

TimeredPreJumpAttack::TimeredPreJumpAttack(const InitArg& arg) : PreJumpAttack(arg) {}

TimeredPreJumpAttack::~TimeredPreJumpAttack() = default;

bool TimeredPreJumpAttack::init_(sead::Heap* heap) {
    return PreJumpAttack::init_(heap);
}

// NON_MATCHING: the compiler schedules the independent loads of the global random instance and
// the Time/TimeRand parameters in a different order; the logic is identical.
void TimeredPreJumpAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    PreJumpAttack::enter_(params);
    mTimer = *mTime_s + static_cast<s32>(sead::GlobalRandom::instance()->getU32(*mTimeRand_s));
    mFlags.set(Flag::Changeable);
}

void TimeredPreJumpAttack::leave_() {
    PreJumpAttack::leave_();
}

void TimeredPreJumpAttack::loadParams_() {
    PreJumpAttack::loadParams_();
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
}

void TimeredPreJumpAttack::calc_() {
    PreJumpAttack::calc_();
    ksys::Timer::update(&mTimer, -1.0f);
    if (mTimer < 0.0f)
        setFinished();
}

}  // namespace uking::action
