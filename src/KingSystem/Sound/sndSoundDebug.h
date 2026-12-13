#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace aal {
class StreamingViewer;
}

namespace ksys::snd {

/// Tracks the sound playback state and periodically reports it through PlayReportMgr.
class SoundDebug {
public:
    /// The sound states that are tracked and reported while they are active.
    SEAD_ENUM(PlayingState, PlayingFieldBattleBgmEasy, PlayingFieldBattleBgmMiddle,
              PlayingFieldBattleBgmHard, PlayingEnvBgmDay, PlayingEnvBgmNight, RidingHorse,
              PlayingHorseBgm, PlayingSpotBgm)

    /// The events that debug reports are tagged with.
    SEAD_ENUM(ReportEvent, BgmStopSoon, UpdateStreamMax)

    virtual ~SoundDebug() = default;

    /// Increments the counters of the active sound states and reports them every 30 frames.
    void debugReportStatus();

    /// Reports a debug message tagged with the text for @p event.
    static void debugReportStatus2(bool flag, u64 event, const char* fmt, ...);

private:
    // 0x08: whether each sound state was active during the current frame.
    sead::SafeArray<bool, 8> mPlayingStateEnabled;
    // 0x10: how many consecutive frames each sound state has been active for.
    sead::SafeArray<s32, 8> mPlayingStateFrames = {-1, -1, -1, -1, -1, -1, -1, -1};
    // 0x30
    aal::StreamingViewer* mStreamingViewer = nullptr;
    // 0x38
    s32 mMaxInstanceNum = 0;
    // 0x3c
    s32 mMaxTrackNum = 0;
    // 0x40
    s32 mMaxChannelNum = 0;
};
KSYS_CHECK_SIZE_NX150(SoundDebug, 0x48);

}  // namespace ksys::snd
