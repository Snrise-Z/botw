#include "KingSystem/Sound/sndSoundDuckingGroup.h"

#include "KingSystem/Sound/sndSoundDuckingGroupSet.h"

namespace ksys::snd {

SoundDuckingGroup::~SoundDuckingGroup() = default;

void SoundDuckingGroupSet::calc() {
    for (s32 i = 0; i < mGroups.size(); ++i) {
        auto& group = mGroups[i];
        if (group.isClaimed())
            group.calc();
    }
}

void SoundDuckingEntry::enableTimedDuckingEntry() {
    if (!mEnabled)
        mEnabled = true;

    mTimer = 0;
}

}  // namespace ksys::snd
