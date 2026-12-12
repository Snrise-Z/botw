#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace ksys::phys {
class CollisionInfo;
class ContactPointInfo;
}  // namespace ksys::phys

namespace uking::act {

/// Physics-driven actor that area tag actions observe collisions and contact points on.
class AreaActor {
public:
    static ksys::phys::CollisionInfo*
    getCollisionInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static ksys::phys::ContactPointInfo*
    getContactPointInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
};

}  // namespace uking::act
