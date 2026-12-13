#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Game/gameMiniGameTimerBase.h"

/// Manages the timer of the currently running mini-game (e.g. the Trial of the Sword).
class EventMgrMiniGame : public ksys::game::MiniGameTimerBase {
public:
    /// The progress of the mini-game timer, stored in the base's mode field.
    enum class State : u32 {
        Idle = 0,
        Running = 1,
        Finished = 2,
    };

    static EventMgrMiniGame* instance() { return sInstance; }

    /// Returns the number of milliseconds that have elapsed since the mini-game started.
    int getTimerMs() const;

    /// Returns whether the timer has finished counting down.
    bool isFinished() const { return static_cast<State>(getMode()) == State::Finished; }

    static EventMgrMiniGame* sInstance;
};
KSYS_CHECK_SIZE_NX150(EventMgrMiniGame, 0x20);
