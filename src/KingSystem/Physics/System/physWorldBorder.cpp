#include "KingSystem/Physics/System/physWorldBorder.h"
#include <Havok/Physics2012/Dynamics/Entity/hkpEntity.h>
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyRequestMgr.h"
#include "KingSystem/Physics/System/physSystem.h"

namespace ksys::phys {

WorldBorder::WorldBorder(ContactLayerType layer_type, hkpWorld* world)
    : hkpBroadPhaseBorder(world), mLayerType(layer_type) {}

WorldBorder::~WorldBorder() = default;

void WorldBorder::maxPositionExceededCallback(hkpEntity* body) {
    auto* rigid_body = reinterpret_cast<RigidBody*>(body->getUserData());
    if (!rigid_body)
        return;

    const auto type = static_cast<u32>(rigid_body->getType());
    if (type <= 6 && ((1u << type) & 0x58u) != 0)
        return;

    System::instance()->getRigidBodyRequestMgr()->onMaxPositionExceeded(mLayerType, rigid_body);
}

}  // namespace ksys::phys
