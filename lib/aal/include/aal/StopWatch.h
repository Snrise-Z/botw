#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

/// Accumulates elapsed playback time. The elapsed time is negative while stopped.
class StopWatch {
public:
    StopWatch();
    virtual ~StopWatch() = default;

    void start();
    void stop();
    void calc();

    f32 getElapsedTime() const { return mElapsedTime; }

private:
    f32 mElapsedTime;  // 0x08
};
KSYS_CHECK_SIZE_NX150(StopWatch, 0x10);

}  // namespace aal
