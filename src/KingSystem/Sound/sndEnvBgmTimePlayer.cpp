#include "KingSystem/Sound/sndEnvBgmTimePlayer.h"

namespace ksys::snd {

void EnvBgmTimePlayer::schedulePart(const sead::SafeString& name, u32 wait_count, f32 volume,
                                    f32 pan, u8 part) {
    if (!mSchedulingEnabled)
        return;

    if (wait_count == 0) {
        if (auto* instance = play(name)) {
            instance->setVolume(volume);
            if (pan != 0.0f)
                instance->setPan(pan);
        }
        return;
    }

    // A zero remaining count marks a free slot. The player applies the mix at playback time.
    for (s32 i = 0; i < mScheduledParts.size(); ++i) {
        auto* request = mScheduledParts.get(i);
        if (request->remaining != 0)
            continue;

        request->name.clear();
        request->name.append(name);
        request->part = part;
        request->remaining = wait_count;
        request->waitCount = wait_count;
        request->volume = volume;
        request->pan = pan;
        break;
    }
}

}  // namespace ksys::snd
