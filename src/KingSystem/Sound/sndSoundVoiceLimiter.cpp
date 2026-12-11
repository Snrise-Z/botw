#include "KingSystem/Sound/sndSoundVoiceLimiter.h"

namespace ksys::snd {

SoundVoiceLimiter::SoundVoiceLimiter() = default;

SoundVoiceLimiter::~SoundVoiceLimiter() {
    for (s32 i = 0; i < 11; ++i) {
        Group& group = mGroups[i];
        group.mActiveVoices.clear();
        group.mActiveVoices.freeBuffer();
        group.mStoppingVoices.clear();
        group.mStoppingVoices.freeBuffer();
    }
}

}  // namespace ksys::snd
