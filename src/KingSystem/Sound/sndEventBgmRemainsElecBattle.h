#pragma once

#include "KingSystem/Sound/sndEventBgmRemainsBattleBase.h"

namespace ksys::snd {

class EventBgmRemainsElecBattle : public EventBgmRemainsBattleBase {
public:
    SEAD_RTTI_OVERRIDE(EventBgmRemainsElecBattle, EventBgmRemainsBattleBase)
};

/// Returns the currently playing "RemainsElecBattleBgm", if it is playing.
/// 0x7100ffe2d0
EventBgmRemainsElecBattle* getRemainsElecBattleBgmMaybe();

}  // namespace ksys::snd
