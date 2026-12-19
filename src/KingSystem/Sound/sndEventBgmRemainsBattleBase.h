#pragma once

#include "KingSystem/Sound/sndEventBgm.h"

namespace ksys::snd {

/// Base class of the "Remains" event battle BGMs.
class EventBgmRemainsBattleBase : public EventBgm {
public:
    SEAD_RTTI_OVERRIDE(EventBgmRemainsBattleBase, EventBgm)

    /// Set while the weather tag requests the RemainsElectric battle music.
    bool mIsElecBattle;  // 0x1e8
    /// Set by EnvMgr::updateBloodMoon while the player is close to the electric remains.
    bool mIsElecBattleClose;  // 0x1e9
};

}  // namespace ksys::snd
