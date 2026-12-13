#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Physics/RigidBody/TeraMesh/physTeraMeshRigidBodyHandle.h"
#include "KingSystem/Physics/System/physRigidBodyDividedMeshShapeParam.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::phys {

class TerrainHeightFieldBodyHolder;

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
    s32 mGridCountX;                                  // 0x16c
    s32 mGridCountY;                                  // 0x170
    s32 mCurrentGridX;                                // 0x174
    s32 mCurrentGridY;                                // 0x178
    /// Grid coordinates of the 2x2 block of height field tiles that are currently loaded.
    s32 mHeightFieldGridXMax;  // 0x17c
    s32 mHeightFieldGridYMax;  // 0x180
    s32 mHeightFieldGridXMin;  // 0x184
    s32 mHeightFieldGridYMin;  // 0x188
    /// Whether every TeraMesh rigid body of the current grid has been loaded into the world.
    u8 mTeraMeshLoaded;  // 0x18c
};
KSYS_CHECK_SIZE_NX150(RigidBodyDividedMeshShapeMgr, 0x190);

}  // namespace ksys::phys
