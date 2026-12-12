#include "KingSystem/Physics/RigidBody/TerrainHeightField/physTerrainHeightFieldRigidBody.h"
#include <Havok/Physics2012/Dynamics/Entity/hkpRigidBody.h>

namespace ksys::phys {

TerrainHeightFieldRigidBody::~TerrainHeightFieldRigidBody() {
    removeFromWorldImmediately(nullptr);
    mHkBody->setName(nullptr);
    mHkBody->deallocateInternalArrays();
    mHkBody->removeReference();
}

}  // namespace ksys::phys
