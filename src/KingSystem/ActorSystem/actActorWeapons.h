#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {

class Actor;

/// Manages the weapons of an actor.
class ActorWeapons {
public:
    /// Resets any weapon link in this actor's weapon list that points to `actor`.
    void resetBaseProcLinkForActor(Actor* actor);
};

}  // namespace ksys::act
