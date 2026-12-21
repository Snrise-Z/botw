#pragma once

#include "Game/Actor/System/actBodyHit.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace ksys::phys {
class RigidBody;
}

namespace uking::act {

/// The list of body hits collected by an actor's contact collector.
///
/// Only the parts that are needed so far are modelled here: the eight hit entries and the
/// callback that is invoked when a hit is processed.
class ActorBodyHitList {
public:
    using ContactCallback = bool (*)(ksys::act::Actor* actor,
                                     ksys::act::ActorLinkConstDataAccess* accessor,
                                     ksys::phys::RigidBody* other_body,
                                     ksys::phys::RigidBody* body);

    /* 0x000 */ BodyHit mBodyHits[8];
    /* 0x580 */ u8 _580[8];
    /* 0x588 */ ContactCallback mContactCallback{};
};
KSYS_CHECK_SIZE_NX150(ActorBodyHitList, 0x590);

}  // namespace uking::act
