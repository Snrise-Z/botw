#pragma once

namespace ksys::snd {

/// Direct command interface for the wind battle player owned by the BGM entry list.
class EventBgmRemainsWindBattle {
public:
    void jump();
};

EventBgmRemainsWindBattle* getRemainsWindBattleBgmMaybe();

}  // namespace ksys::snd
