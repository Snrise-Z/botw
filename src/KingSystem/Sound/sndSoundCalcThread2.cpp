#include "KingSystem/Sound/sndSoundCalcThread2.h"

#include <prim/seadSafeString.h>
#include <time/seadTickSpan.h>
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

SoundCalcThread2::SoundCalcThread2(sead::Heap* heap)
    : sead::Thread("SoundCalcThread", heap, sead::Thread::cDefaultPriority,
                   sead::MessageQueue::BlockType::NonBlocking, 0x7fffffff, 0x8000, 0x20) {}

void SoundCalcThread2::calc_(sead::MessageQueue::Element msg) {
    if (!mRegisteredJobs) {
        auto* system = ksys::phys::System::instance();
        if (system != nullptr) {
            const sead::SafeString name = "SoundCalcThread";
            system->runJobsMaybe(name);
            mRegisteredJobs = true;
        }
    }

    sead::Thread::sleep(sead::TickSpan::makeFromSeconds(1) * (1.0f / 30));
    SoundMgr::instance()->calc();
}

}  // namespace ksys::snd
