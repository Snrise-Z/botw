#include "KingSystem/Physics/RigidBody/TerrainHeightField/physTerrainHeightFieldRigidBody.h"
#include <Havok/Physics2012/Dynamics/Entity/hkpRigidBody.h>
#include "KingSystem/Physics/RigidBody/TerrainHeightField/physTerrainWaterHeightFieldRigidBody.h"

namespace ksys::phys {

TerrainHeightFieldRigidBody::~TerrainHeightFieldRigidBody() {
    removeFromWorldImmediately(nullptr);
    mHkBody->setName(nullptr);
    mHkBody->deallocateInternalArrays();
    mHkBody->removeReference();
}

// Defined here so that the base class destructor is visible and can be inlined, matching the
// original binary.
TerrainWaterHeightFieldRigidBody::~TerrainWaterHeightFieldRigidBody() = default;

}  // namespace ksys::phys
