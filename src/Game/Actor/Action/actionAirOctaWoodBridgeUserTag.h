#pragma once

#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::phys {
class RigidBody;
}

namespace uking::action {

/// The physics user tag attached to an AirOctarock's wooden bridge body. It records the impulse
/// applied to the bridge so that the bridge action can tell when the bridge must give way.
class AirOctaWoodBridgeUserTag : public ksys::act::PhysicsUserTag {
    SEAD_RTTI_OVERRIDE(AirOctaWoodBridgeUserTag, ksys::act::PhysicsUserTag)
public:
    explicit AirOctaWoodBridgeUserTag(ksys::act::Actor* actor) : PhysicsUserTag(actor) {}

    void onImpulse(ksys::phys::RigidBody* body_a, ksys::phys::RigidBody* body_b,
                   float impulse_a) override;

    /// The most recent impulse that was applied to the bridge; the bridge gives way once it
    /// becomes large enough.
    f32 mImpulse = 0.0f;  // 0x18
};
KSYS_CHECK_SIZE_NX150(AirOctaWoodBridgeUserTag, 0x20);

}  // namespace uking::action
