#pragma once

#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Temporarily changes an actor's motion type or gravity factor and restores it later.
/// Only the operations used by actions and the exact layout are modelled so far.
class TemporaryMotionTypeOrGravityChanger : public ksys::act::CCAccessor {
public:
    TemporaryMotionTypeOrGravityChanger();
    ~TemporaryMotionTypeOrGravityChanger();

    /// Switches @a actor to hover motion, or, when it has no character controller, removes its
    /// gravity. Returns whether anything was changed.
    bool enter(ksys::act::Actor* actor);
    /// Restores the motion type or gravity factor that enter() changed.
    void restoreGravityOrMotionTypeMaybe(ksys::act::Actor* actor);

private:
    /// Gravity factor saved by enter() when the actor has no character controller.
    /* 0x08 */ f32 mGravityFactor{1.0f};
    /// What enter() changed: 0 nothing, 1 the motion type, 2 the gravity factor.
    /* 0x0c */ s32 mState{};
};
KSYS_CHECK_SIZE_NX150(TemporaryMotionTypeOrGravityChanger, 0x10);

}  // namespace uking::act
