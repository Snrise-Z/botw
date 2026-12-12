#pragma once

#include <thread/seadCriticalSection.h>
#include <thread/seadThread.h>
#include <time/seadTickSpan.h>
#include "KingSystem/Utils/Types.h"

namespace uking {

// TODO: incomplete. Only the nested NexThread class is implemented so far.
class PosTrackerUploader {
public:
    /// Background thread that keeps track of whether the network is available.
    class NexThread : public sead::Thread {
    public:
        // TODO: define once PosTrackerUploader::initNexThread is decompiled. The original
        // constructor is inlined into initNexThread.
        NexThread(const sead::SafeString& name, sead::Heap* heap);
        ~NexThread() override;

    protected:
        void calc_(sead::MessageQueue::Element msg) override;

    private:
        sead::TickSpan mSleepSpan;         // 0x100
        bool mIsNetworkAvailable = false;  // 0x108
        sead::CriticalSection mCS;         // 0x110
    };
    KSYS_CHECK_SIZE_NX150(NexThread, 0x150);
};

}  // namespace uking
