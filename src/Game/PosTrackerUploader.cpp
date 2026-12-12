#include "Game/PosTrackerUploader.h"

#include <nn/nifm.h>
#include <prim/seadScopedLock.h>

namespace uking {

PosTrackerUploader::NexThread::~NexThread() = default;

void PosTrackerUploader::NexThread::calc_(sead::MessageQueue::Element msg) {
    const bool isNetworkAvailable = nn::nifm::IsNetworkAvailable();

    {
        const auto lock = sead::makeScopedLock(mCS);
        mIsNetworkAvailable = isNetworkAvailable;
    }

    sead::Thread::sleep(mSleepSpan);
}

}  // namespace uking
