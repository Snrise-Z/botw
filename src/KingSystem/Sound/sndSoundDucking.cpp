#include "KingSystem/Sound/sndSoundDucking.h"

namespace ksys::snd {

SoundDuckingGroup::~SoundDuckingGroup() = default;

void SoundDuckingEntry::enableTimedDuckingEntry() {
    if (!mEnabled)
        mEnabled = true;

    mTimer = 0;
}

}  // namespace ksys::snd
