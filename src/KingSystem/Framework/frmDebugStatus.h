#pragma once

#include <nn/os.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// A status entry shown on screen (e.g. "now loading").
class DebugStatus {
public:
    DebugStatus(const sead::SafeStringBase<char>& name, u32 type);

    void setStatus(const sead::SafeStringBase<char>& status);
    void clear();
    void startTimer();
    void stopTimer();

private:
    u32 mType;                                               // 0x00
    u32 _4 = 0;                                              // 0x04
    u32 _8 = 0;                                              // 0x08
    bool mTimerRunning = false;                              // 0x0c
    s64 mTimerMs = 0;                                        // 0x10
    nn::os::Tick mTimerStartTick = nn::os::GetSystemTick();  // 0x18
    sead::FixedSafeString<64> mName;                         // 0x20
    sead::FixedSafeString<128> mStatus;                      // 0x78
};
KSYS_CHECK_SIZE_NX150(DebugStatus, 0x110);

}  // namespace ksys::frm
