#include "Game/Actor/Action/actionAirOctaWoodBridgeUserTag.h"

#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

void AirOctaWoodBridgeUserTag::onImpulse(ksys::phys::RigidBody* body_a,
                                         ksys::phys::RigidBody* body_b, float impulse_a) {
    PhysicsUserTag::onImpulse(body_a, body_b, impulse_a);
    mImpulse = impulse_a;
}

}  // namespace uking::action
