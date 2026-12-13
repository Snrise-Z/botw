#include "KingSystem/Framework/frmDebugStatus.h"

#include <time/seadTickSpan.h>

namespace ksys::frm {

DebugStatus::DebugStatus(const sead::SafeStringBase<char>& name, u32 type)
    : mType(type), mName(name) {}

void DebugStatus::setStatus(const sead::SafeStringBase<char>& status) {
    mStatus.copy(status);
}

void DebugStatus::clear() {
    mTimerMs = 0;
    mTimerRunning = false;
    mCurrent = 0;
    mTotal = 0;
    mStatus.clear();
}

void DebugStatus::startTimer() {
    mTimerRunning = true;
    mTimerStartTick = nn::os::GetSystemTick();
}

void DebugStatus::stopTimer() {
    if (mTimerRunning) {
        const auto now = nn::os::GetSystemTick();
        mTimerMs = sead::TickSpan((now - mTimerStartTick).GetInt64Value()).toMilliSeconds();
    }
    mTimerRunning = false;
}

}  // namespace ksys::frm
