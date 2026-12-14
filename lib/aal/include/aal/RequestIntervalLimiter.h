#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "aal/StopWatch.h"

namespace aal {

class SoundSource;

/// Throttles play requests so a source cannot be restarted before a minimum interval has passed.
class RequestIntervalLimiter {
public:
    struct Settings {
        f32 interval;  // 0x00
    };

    RequestIntervalLimiter();
    virtual ~RequestIntervalLimiter() { ; }

    void calc();
    void setup(const Settings& settings);
    bool limit(SoundSource* source);

private:
    StopWatch mStopWatch;  // 0x08
    f32 mInterval;         // 0x18
    bool mStartRequested;  // 0x1c
};
KSYS_CHECK_SIZE_NX150(RequestIntervalLimiter, 0x20);

}  // namespace aal
