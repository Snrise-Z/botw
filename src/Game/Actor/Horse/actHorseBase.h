#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

/// Base class of the rideable horse actors.
// TODO: incomplete. Only the functions needed so far are declared.
class HorseBase {
public:
    /// Returns whether the actor referenced by the accessor is a horse.
    static bool isHorse(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns the animal type of the horse referenced by the accessor (1 if there is no horse).
    static s32 getRiddenAnimalType(const ksys::act::ActorLinkConstDataAccess& accessor);
};

}  // namespace uking::act
