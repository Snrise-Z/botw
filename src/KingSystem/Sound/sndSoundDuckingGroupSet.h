#pragma once

#include <container/seadSafeArray.h>
#include "KingSystem/Sound/sndSoundDuckingGroup.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// One group for each sound-triggered ducker, from Explosion through EnemyImpact.
class SoundDuckingGroupSet {
public:
    SoundDuckingGroupSet();
    virtual ~SoundDuckingGroupSet();

    void calc();

private:
    static constexpr s32 cNumGroups = DuckerType::cEnemyImpact - DuckerType::cExplosion + 1;
    sead::SafeArray<SoundDuckingGroup, cNumGroups> mGroups;
};
KSYS_CHECK_SIZE_NX150(SoundDuckingGroupSet, 0x1568);

}  // namespace ksys::snd
