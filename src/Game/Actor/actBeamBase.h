#pragma once

#include <prim/seadSafeString.h>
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

    /// Makes @a owner the actor the beam follows, sharing its collision group.
    /// The body (0x7100002da8) has not been decompiled yet; only its signature is known.
    void setOwnerAndCollisionGroup(ksys::act::Actor* owner);

    /// Makes @a source the actor the beam originates from, using the @a bone_name bone as its
    /// starting point.
    /// The body (0x7100003804) has not been decompiled yet; only its signature is known.
    void setSourceActorAndBone(ksys::act::Actor* source, const sead::SafeString& bone_name);
};

/// Sets the length of the beam actor accessed by @a accessor.
/// The body (0x7100003b1c) has not been decompiled yet; only its signature is known.
void setBeamLength(f32 length, const ksys::act::ActorLinkConstDataAccess& accessor);

}  // namespace uking::act
