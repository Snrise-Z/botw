#pragma once

#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::action {

/// The physics user tag attached to an AirOctarock's wooden bridge body. It forwards contacts
/// with the bridge to the actor's AI.
class AirOctaWoodBridgeUserTag : public ksys::act::PhysicsUserTag {
    SEAD_RTTI_OVERRIDE(AirOctaWoodBridgeUserTag, ksys::act::PhysicsUserTag)
public:
    explicit AirOctaWoodBridgeUserTag(ksys::act::Actor* actor) : PhysicsUserTag(actor) {}
};
KSYS_CHECK_SIZE_NX150(AirOctaWoodBridgeUserTag, 0x18);

}  // namespace uking::action
