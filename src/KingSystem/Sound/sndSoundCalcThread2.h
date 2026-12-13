#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <thread/seadThread.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// Thread that periodically drives the sound system update.
class SoundCalcThread2 : public sead::Thread {
public:
    explicit SoundCalcThread2(sead::Heap* heap);

    void calc_(sead::MessageQueue::Element msg) override;

private:
    /// Set once the thread has (re)registered its jobs with the physics memory system.
    bool mRegisteredJobs = false;  // 0xfc
};
KSYS_CHECK_SIZE_NX150(SoundCalcThread2, 0x100);

}  // namespace ksys::snd
