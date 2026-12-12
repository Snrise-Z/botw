#pragma once

#include <basis/seadTypes.h>

/// Manages the timer of the currently running mini-game (e.g. the Trial of the Sword).
class EventMgrMiniGame {
public:
    static EventMgrMiniGame* instance() { return sInstance; }

    /// Returns the number of milliseconds that have elapsed since the mini-game started.
    int getTimerMs() const;

    static EventMgrMiniGame* sInstance;
};
