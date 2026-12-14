#pragma once

#include "Game/Actor/actDynamicActor.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

/// Beam actor base class.
/// TODO: incomplete. Only the static helpers needed so far are declared, and the class's
/// members are not modelled yet.
class BeamBase : public DynamicActor {
    SEAD_RTTI_OVERRIDE(BeamBase, DynamicActor)
public:
    /// Returns the beam level of the actor accessed by @a accessor.
    static s32 getBeamLevel(const ksys::act::ActorLinkConstDataAccess& accessor);
};

}  // namespace uking::act
