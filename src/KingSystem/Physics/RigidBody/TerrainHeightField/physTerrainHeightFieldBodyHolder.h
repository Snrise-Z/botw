#pragma once

#include "KingSystem/Physics/RigidBody/TerrainHeightField/physTerrainHeightFieldParam.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::phys {

class RigidBody;
class TerrainHeightFieldShape;

/// Owns the rigid body (and its shape) created for a terrain height field.
class TerrainHeightFieldBodyHolder {
public:
    virtual ~TerrainHeightFieldBodyHolder();

    static TerrainHeightFieldBodyHolder* make(const TerrainHeightFieldParam& param,
                                              sead::Heap* heap);

    /// Destroys the held rigid body (0x7101223ec4).
    void destroy();

private:
    RigidBody* mBody{};                 // 0x08
    TerrainHeightFieldShape* mShape{};  // 0x10
};
KSYS_CHECK_SIZE_NX150(TerrainHeightFieldBodyHolder, 0x18);

}  // namespace ksys::phys
