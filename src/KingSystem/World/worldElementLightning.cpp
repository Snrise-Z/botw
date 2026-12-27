#include "KingSystem/World/worldElementLightning.h"

#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/World/worldManager.h"

namespace ksys::world {

void ElementLightningShockwave::emitToWorldMaybe(bool, bool fixed, bool) {
    if (mRigidBody)
        mRigidBody->setFixed(phys::Fixed{fixed}, phys::PreserveVelocities{true});
}

ElementLightningFire* ElementLightningFire::create(const LightningStrike& strike) {
    auto* world = Manager::instance()->getChemicalMgr()->mChemicalWorld;
    if (!world)
        return nullptr;
    return createElementLightningFire(world, strike);
}

void ElementLightningFire::emitToWorldMaybe(bool, bool fixed, bool) {
    if (mRigidBody)
        mRigidBody->setFixed(phys::Fixed{fixed}, phys::PreserveVelocities{true});
}

}  // namespace ksys::world
