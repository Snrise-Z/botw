#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::tera {
class System;
}

namespace ksys::phys {

class TerrainHeightFieldBodyHolder;

/// A pair of grid coordinates or cell sizes.
struct GridVec2i {
    s32 x;
    s32 y;
};

/// A resource handle for one cell of the divided TeraMesh rigid body grid.
struct TeraMeshRigidBodyHandle {
    res::Handle mHandle;  // 0x00
    s32 mGridX = -1;      // 0x50
    s32 mGridY = -1;      // 0x54
};
KSYS_CHECK_SIZE_NX150(TeraMeshRigidBodyHandle, 0x58);

/// Parameters used to create a RigidBodyDividedMeshShapeMgr.
class RigidBodyDividedMeshShapeParam {
public:
    sead::FixedSafeString<256> name;            // 0x00
    s32 size_x = 0;                             // 0x118
    s32 size_y = 0;                             // 0x11c
    GridVec2i origin;                           // 0x120
    GridVec2i cell_size;                        // 0x128
    sead::Vector3f position;                    // 0x130
    ksys::tera::System* tera_system = nullptr;  // 0x140
};
KSYS_CHECK_SIZE_NX150(RigidBodyDividedMeshShapeParam, 0x148);

/// Manages the rigid bodies of the terrain, divided into a grid of cells.
class RigidBodyDividedMeshShapeMgr {
public:
    RigidBodyDividedMeshShapeMgr(const RigidBodyDividedMeshShapeParam& param, sead::Heap* heap);
    virtual ~RigidBodyDividedMeshShapeMgr();

    static RigidBodyDividedMeshShapeMgr* makeInstance(const RigidBodyDividedMeshShapeParam& param,
                                                      sead::Heap* heap);

    /// Loads the TeraMesh rigid body resource for the given grid cell.
    void loadTeraMeshRigidBody(TeraMeshRigidBodyHandle& handle);

private:
    sead::FixedSafeString<256> mName;                 // 0x08
    u32 mNumHandles = 0;                              // 0x120
    TeraMeshRigidBodyHandle* mHandles = nullptr;      // 0x128
    TerrainHeightFieldBodyHolder* mHolders[4]{};      // 0x130
    sead::Vector3f mPosition = sead::Vector3f::zero;  // 0x150
    GridVec2i mOrigin;                                // 0x15c
    GridVec2i mCellSize;                              // 0x164
    s32 mGridCountX = 0;                              // 0x16c
    s32 mGridCountY = 0;                              // 0x170
    s32 mCurrentGridX = 0;                            // 0x174
    s32 mCurrentGridY = 0;                            // 0x178
    s32 _17c = 0;                                     // 0x17c
    s32 _180 = 0;                                     // 0x180
    s32 _184 = 0;                                     // 0x184
    s32 _188 = 0;                                     // 0x188
    u8 _18c = 0;                                      // 0x18c
};
KSYS_CHECK_SIZE_NX150(RigidBodyDividedMeshShapeMgr, 0x190);

}  // namespace ksys::phys
