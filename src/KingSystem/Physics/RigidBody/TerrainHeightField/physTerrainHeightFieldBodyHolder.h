#pragma once

#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class RigidBody;
class TerrainHeightFieldShape;

/// Owns the rigid body (and its shape) created for a terrain height field.
class TerrainHeightFieldBodyHolder {
public:
    virtual ~TerrainHeightFieldBodyHolder();

private:
    RigidBody* mBody{};                 // 0x08
    TerrainHeightFieldShape* mShape{};  // 0x10
};
KSYS_CHECK_SIZE_NX150(TerrainHeightFieldBodyHolder, 0x18);

}  // namespace ksys::phys
