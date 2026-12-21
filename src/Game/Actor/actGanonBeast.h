#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::act {

/// Returns the current life phase (0-4) of the four-footed beast.
s32 getGanonBeastPhaseFromLife(ksys::act::Actor* actor);

/// Returns whether the four-footed beast's life has reached zero.
bool isGanonBeastLifeZero(ksys::act::Actor* actor);

/// Returns whether the four-footed beast is in one of the life ranges that trigger a form change.
bool isGanonBeastFormChangeLifeMaybe(ksys::act::Actor* actor);

}  // namespace uking::act
