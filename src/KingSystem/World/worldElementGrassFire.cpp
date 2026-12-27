#include "KingSystem/World/worldElementGrassFire.h"

#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"

namespace ksys::world {

void ElementGrassFire::emitToWorldMaybe(bool, bool fixed, bool) {
    if (mRigidBody)
        mRigidBody->setFixed(phys::Fixed{fixed}, phys::PreserveVelocities{true});
}

void ElementGrassFireWarm::emitToWorldMaybe(bool, bool fixed, bool) {
    if (mRigidBody)
        mRigidBody->setFixed(phys::Fixed{fixed}, phys::PreserveVelocities{true});
}

}  // namespace ksys::world
