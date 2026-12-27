#include "Game/Actor/Action/actionTimeSpecControllerRumble.h"
#include "KingSystem/System/Rumble.h"

namespace uking::action {

TimeSpecControllerRumble::TimeSpecControllerRumble(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

TimeSpecControllerRumble::~TimeSpecControllerRumble() = default;

bool TimeSpecControllerRumble::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void TimeSpecControllerRumble::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* rumble = ksys::Rumble::instance()) {
        const u32 duration = u32(*mSeconds_d);
        u64 pattern;
        switch (*mPattern_s) {
        case 2:
            pattern = 5;
            break;
        case 1:
            pattern = 4;
            break;
        default:
            pattern = 3;
            break;
        }
        rumble->startForDuration(pattern, duration);
        mStartTime.setNow();
    }
}

void TimeSpecControllerRumble::leave_() {
    ksys::act::ai::Action::leave_();
}

void TimeSpecControllerRumble::loadParams_() {
    getStaticParam(&mPattern_s, "Pattern");
    getDynamicParam(&mSeconds_d, "Seconds");
    getDynamicParam(&mIsWait_d, "IsWait");
}

void TimeSpecControllerRumble::calc_() {
    if (*mIsWait_d) {
        // Unlike the rumble duration, the action's wait threshold is signed.
        if (*mSeconds_d > mStartTime.diffToNow().toS64() / sead::TickSpan::cFrequency)
            return;

        if (auto* rumble = ksys::Rumble::instance())
            rumble->stop();
    }
    setFinished();
}

}  // namespace uking::action
