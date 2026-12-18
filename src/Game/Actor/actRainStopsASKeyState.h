#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Tracks the "RainStops" animation sequence key that some actors play when the rain stops.
class RainStopsASKeyState {
public:
    struct Timer {
        /* 0x00 */ f32 value;
        /* 0x04 */ f32 previous_value;
        /* 0x08 */ f32 rate;
    };

    explicit RainStopsASKeyState(ksys::act::Actor* actor);

    /// The actor the state belongs to.
    /* 0x00 */ ksys::act::Actor* mActor;
    /// Timer that measures how long it has not been raining.
    /* 0x08 */ Timer mNoRainTimer;
    /// Timer that measures how long the actor has been waiting to play the key.
    /* 0x14 */ Timer mWaitTimer;
    /// Whether it is currently raining.
    /* 0x20 */ bool mIsRaining;
    /// Whether the restart key has been requested.
    /* 0x21 */ bool mRestartRequested;
    /// Minimum time before the key may be played again.
    /* 0x24 */ f32 mMinInterval;
    /// Random part of the time before the key may be played again.
    /* 0x28 */ f32 mRandInterval;
    /// Value the "Restart" key is reset to.
    /* 0x2c */ f32 mRestartValue;
};
KSYS_CHECK_SIZE_NX150(RainStopsASKeyState, 0x30);

/// Initialises @a state for @a actor.
void initRainStopsASKeyState(RainStopsASKeyState* state, ksys::act::Actor* actor);

inline RainStopsASKeyState::RainStopsASKeyState(ksys::act::Actor* actor) {
    initRainStopsASKeyState(this, actor);
}

/// Resets @a state as if it had just rained.
void resetRainStopsASKeyState(RainStopsASKeyState* state);

/// Updates @a state; plays the "RainStops" animation key when the rain has stopped.
void updateRainStopsASKey(RainStopsASKeyState* state);

}  // namespace uking::act
