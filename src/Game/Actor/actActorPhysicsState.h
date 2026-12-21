#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Physics/physDefines.h"

namespace uking::act {

/// State saved by disableActorPhysicsAndTargeting so that restoreActorPhysicsAndTargeting can
/// undo the change.
struct ActorPhysicsState {
    /* 0x00 */ ksys::phys::MotionType mMotionType = ksys::phys::MotionType::Fixed;
    /* 0x04 */ u32 mLifeGageState = 0;
    /* 0x08 */ bool mIgnoreImpulses = false;
    /* 0x09 */ bool mEffectsDisabled = true;
    /* 0x0a */ bool mStepUp = true;
};

}  // namespace uking::act
