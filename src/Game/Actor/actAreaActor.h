#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::phys {
class CollisionInfo;
class ContactPointInfo;
}  // namespace ksys::phys

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

/// The actor that marks an area used by area actions.
class AreaActor : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(AreaActor, ksys::act::Actor)
public:
    /// Returns the collision info that tracks the colliding bodies of the actor's area,
    /// or nullptr if there is none.
    static ksys::phys::CollisionInfo*
    getField848(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns the contact point info of the actor's area, or nullptr if there is none.
    static ksys::phys::ContactPointInfo*
    getContactPointInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
};

}  // namespace uking::act
