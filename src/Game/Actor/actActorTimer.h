#pragma once

#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking {

/// A timer that advances using the time scale of a specific actor.
class ActorTimer {
public:
    explicit ActorTimer(ksys::act::Actor* actor) : mActor(actor), mTimer(1.0f, 1.0f, 0.0f) {}

    ActorTimer(ksys::act::Actor* actor, f32 value, f32 rate)
        : mActor(actor), mTimer(value, value, rate) {}

    /// Advances the timer by one frame.
    void update();

    void reset(f32 value, f32 rate = -1.0f) { mTimer.reset(value, rate); }

    f32 getValue() const { return mTimer.value; }

private:
    // 0x0: the actor whose time scale the timer follows.
    ksys::act::Actor* mActor{};
    // 0x8
    ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(ActorTimer, 0x18);

}  // namespace uking
