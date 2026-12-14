#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

class SoundSource;

/// Caps the number of play requests that are handed to the active list and staggers the start
/// of the remaining requests.
class RequestSoundLimiter {
public:
    struct Settings {
        s32 requestSoundLimit;   // 0x00
        s32 startDelayCount;     // 0x04
        f32 startDelayTime;      // 0x08
        f32 volumeRatio;         // 0x0c
        f32 priorityRatio;       // 0x10
        u8 ignoreStopOrVirtual;  // 0x14
    };

    RequestSoundLimiter();
    virtual ~RequestSoundLimiter();

    void setup(const Settings& settings);
    virtual void calcLimit(sead::OffsetList<SoundSource>* request_list,
                           sead::OffsetList<SoundSource>* active_list);

private:
    s32 mRequestSoundLimit;   // 0x08
    s32 mStartDelayCount;     // 0x0c
    f32 mStartDelayTime;      // 0x10
    f32 mVolumeRatio;         // 0x14
    f32 mPriorityRatio;       // 0x18
    u8 mIgnoreStopOrVirtual;  // 0x1c
};

KSYS_CHECK_SIZE_NX150(RequestSoundLimiter, 0x20);

}  // namespace aal
