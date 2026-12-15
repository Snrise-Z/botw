#include "aal/StopWatch.h"

#include "aal/Settings.h"
#include "aal/SystemAccessor.h"

namespace aal {

StopWatch::StopWatch() : mElapsedTime(-1.0f) {}

void StopWatch::start() {
    mElapsedTime = 0.0f;
}

void StopWatch::stop() {
    mElapsedTime = -1.0f;
}

void StopWatch::calc() {
    if (mElapsedTime >= 0.0f) {
        Settings* const settings = SystemAccessor::getSettings();
        if (settings != nullptr)
            mElapsedTime += settings->getFrameDelta();
    }
}

}  // namespace aal
