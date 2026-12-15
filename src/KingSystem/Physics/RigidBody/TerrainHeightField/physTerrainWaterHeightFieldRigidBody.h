#pragma once

#include "KingSystem/Physics/RigidBody/TerrainHeightField/physTerrainHeightFieldRigidBody.h"

namespace ksys::phys {

/// A terrain height field rigid body that also represents the water surface.
class TerrainWaterHeightFieldRigidBody : public TerrainHeightFieldRigidBody {
public:
    ~TerrainWaterHeightFieldRigidBody() override;
};
KSYS_CHECK_SIZE_NX150(TerrainWaterHeightFieldRigidBody, 0xE0);

}  // namespace ksys::phys
