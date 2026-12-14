#include "aal/RequestIntervalLimiter.h"

#include "aal/SoundSource.h"

namespace aal {

RequestIntervalLimiter::RequestIntervalLimiter() : mInterval(0.0f), mStartRequested(false) {
    mStopWatch.stop();
    // A freshly created limiter must not have a start request queued.
    mStartRequested = false;
}

void RequestIntervalLimiter::calc() {
    mStopWatch.calc();

    const f32 elapsed = mStopWatch.getElapsedTime();
    if (elapsed >= 0.0f) {
        if (elapsed >= mInterval)
            mStopWatch.stop();
    } else if (mStartRequested) {
        mStopWatch.start();
    }

    mStartRequested = false;
}

void RequestIntervalLimiter::setup(const Settings& settings) {
    if (settings.interval >= 0.0f)
        mInterval = settings.interval;
}

bool RequestIntervalLimiter::limit(SoundSource* source) {
    if (source == nullptr)
        return false;

    if (source->isLooped())
        return true;

    if (mStopWatch.getElapsedTime() >= 0.0f) {
        source->stopForce();
        return false;
    }

    mStartRequested = true;
    return true;
}

}  // namespace aal
