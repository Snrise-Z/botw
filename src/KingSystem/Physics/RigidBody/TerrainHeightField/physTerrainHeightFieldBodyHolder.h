#pragma once

#include <cfloat>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::tera {
class System;
}

namespace ksys::phys {

class RigidBody;
class TerrainHeightFieldShape;

/// A pair of floating-point bounds.
struct GridVec2f {
    f32 x;
    f32 y;
};

/// Parameters used to create a terrain height field body for one part of the map.
struct TerrainHeightFieldParam {
    ksys::tera::System* tera_system{};         // 0x00
    u32 _8 = 1;                                // 0x08
    s32 index = 0;                             // 0x0c
    u32 _10 = 8;                               // 0x10
    GridVec2f extent_min{FLT_MAX, FLT_MAX};    // 0x14
    GridVec2f extent_max{-FLT_MAX, -FLT_MAX};  // 0x1c
    sead::Vector3f position;                   // 0x24
    f32 _30 = 0;                               // 0x30
    bool _34 = false;                          // 0x34
};
KSYS_CHECK_SIZE_NX150(TerrainHeightFieldParam, 0x38);

/// Owns the rigid body (and its shape) created for a terrain height field.
class TerrainHeightFieldBodyHolder {
public:
    virtual ~TerrainHeightFieldBodyHolder();

    static TerrainHeightFieldBodyHolder* make(const TerrainHeightFieldParam& param,
                                              sead::Heap* heap);

    void addToWorld();
    void removeFromWorld();

private:
    RigidBody* mBody{};                 // 0x08
    TerrainHeightFieldShape* mShape{};  // 0x10
};
KSYS_CHECK_SIZE_NX150(TerrainHeightFieldBodyHolder, 0x18);

}  // namespace ksys::phys
