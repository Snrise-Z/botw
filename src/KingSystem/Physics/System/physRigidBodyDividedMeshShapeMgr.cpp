#include "KingSystem/Physics/System/physRigidBodyDividedMeshShapeMgr.h"
#include <basis/seadNew.h>
#include <filedevice/seadFileDevice.h>
#include <heap/seadHeap.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/Physics/RigidBody/TeraMesh/physTeraMeshRigidBody.h"
#include "KingSystem/Physics/RigidBody/TeraMesh/physTeraMeshRigidBodyResource.h"
#include "KingSystem/Physics/RigidBody/TerrainHeightField/physTerrainHeightFieldBodyHolder.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Resource/resLoadRequest.h"

namespace ksys::phys {

RigidBodyDividedMeshShapeMgr*
RigidBodyDividedMeshShapeMgr::makeInstance(const RigidBodyDividedMeshShapeParam& param,
                                           sead::Heap* heap) {
    auto* mgr = new (heap) RigidBodyDividedMeshShapeMgr(param, heap);
    System::instance()->setRigidBodyDividedMeshShapeMgr(mgr);
    return mgr;
}

// NON_MATCHING: the FLT_MAX extent bounds are materialised with separate stores rather than one
// combined store, and the surrounding instructions are scheduled differently.
RigidBodyDividedMeshShapeMgr::RigidBodyDividedMeshShapeMgr(
    const RigidBodyDividedMeshShapeParam& param, sead::Heap* heap)
    : mName(param.name) {
    mOrigin = param.origin;
    mCellSize = param.cell_size;
    mGridCountX = param.size_x / param.cell_size.x;
    mGridCountY = param.size_y / param.cell_size.y;

    mCurrentGridX = -1;
    mCurrentGridY = -1;
    mHeightFieldGridXMax = -1;
    mHeightFieldGridYMax = -1;
    mHeightFieldGridXMin = -1;
    mHeightFieldGridYMin = -1;
    mTeraMeshLoaded = 0;

    if (auto* handles = new (heap, 8, std::nothrow) TeraMeshRigidBodyHandle[9]) {
        mHandles = handles;
        mNumHandles = 9;
    }

    TerrainHeightFieldParam hf_param;
    hf_param.tera_system = param.tera_system;
    hf_param.position = param.position;

    for (int i = 0; i < 4; ++i) {
        hf_param.index = i;
        mHolders[i] = TerrainHeightFieldBodyHolder::make(hf_param, heap);
    }
}

// NON_MATCHING: the rigid body pointer used for the cleanup is resolved with a conditional move
// rather than a branch, and the handle count is kept at 32 bits; semantics are identical.
RigidBodyDividedMeshShapeMgr::~RigidBodyDividedMeshShapeMgr() {
    for (auto*& holder : mHolders) {
        if (holder) {
            holder->destroy();
            delete holder;
        }
    }

    auto* handle = mHandles;
    for (u32 n = mNumHandles; n != 0; --n, ++handle) {
        auto* res = sead::DynamicCast<TeraMeshRigidBodyResource>(handle->mHandle.getResource());
        if (res && res->getRigidBody() && res->getRigidBody()->isAddedToWorld()) {
            sead::DynamicCast<TeraMeshRigidBodyResource>(handle->mHandle.getResource())
                ->getRigidBody()
                ->removeFromWorldImmediately(nullptr);
        }
    }

    if (mHandles) {
        delete[] mHandles;
        mHandles = nullptr;
        mNumHandles = 0;
    }

    System::instance()->setRigidBodyDividedMeshShapeMgr(nullptr);
}

void RigidBodyDividedMeshShapeMgr::loadTeraMeshRigidBody(TeraMeshRigidBodyHandle& handle) {
    if (!handle.mHandle.requestedLoad()) {
        res::LoadRequest request;
        request.mLaneId = 2;
        request.mRequester = "RigidBodyDividedMeshShapeMgr";
        request.mIsOnDemandLoad = true;

        sead::FixedSafeString<256> path;
        path.format("%s/%d-%d.hktmrb", mName.cstr(), handle.mGridX, handle.mGridY);

        if (auto* aoc_mgr = aoc::Manager::instance())
            request.mAocFileDevice = aoc_mgr->getFileDeviceForTeraMesh(path);

        handle.mHandle.requestLoad(path, &request, nullptr);
    }

    if (handle.mHandle.isReadyOrNeedsParse())
        handle.mHandle.parseResource(nullptr);
}

}  // namespace ksys::phys
