#pragma once

namespace ksys::snd {

/// Direct command interface for the fire battle player owned by the BGM entry list.
class EventBgmRemainsFireBattle {
public:
    /// Selects FoundWaitSec for the first alert and FoundAgainWaitSec for subsequent alerts.
    void alert(bool first);
};

EventBgmRemainsFireBattle* getRemainsFireBattleBgmMaybe();

}  // namespace ksys::snd
