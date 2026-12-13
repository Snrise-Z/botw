#include "KingSystem/Graphics/gfxForestRenderer.h"

namespace ksys::gfx {

ForestRenderer::ForestRenderer()
    : mPostRunCallback{&mTaskFlags, &TaskFlags::invoked1},
      mRunCallback{this, &ForestRenderer::invoked2},
      mRunCallback2{this, &ForestRenderer::invoked3} {}

// NON_MATCHING: the original and this build order a few independent stores differently and this
// build merges two adjacent zero stores into one; the sequence of operations is the same.
ForestRenderer::~ForestRenderer() {
    releaseResource(false);

    mModelPair.release();
    mItemArray.release();

    // Release the instances before freeing the array they are stored in.
    Instance* const instances = mInstances;
    const s32 num_instances = mInstanceCount;
    for (s32 i = 0; i < num_instances; ++i)
        instances[i].release();
    delete[] mInstances;
    mInstances = nullptr;
    mInstanceCount = 0;

    mDrawObjMgr.release();

    delete[] mResHandles;
    mResHandles = nullptr;
    mResHandleCount = 0;

    if (mWorkHeap) {
        mWorkHeap->destroy();
        mWorkHeap = nullptr;
    }
}

void ForestRenderer::Instance::release() {
    if (mVertexData) {
        delete[] static_cast<u8*>(mVertexData);
        mVertexData = nullptr;
        mNumVertices = 0;
    }

    mHeap = nullptr;

    for (s32 i = 0; i < mNumUnits; ++i)
        mUnits[i].release();
    delete[] mUnits;
    mUnits = nullptr;
    mNumUnits = 0;

    if (mDrawUnitData) {
        delete[] static_cast<u8*>(mDrawUnitData);
        mDrawUnitData = nullptr;
        mNumDrawUnits = 0;
    }
}

void ForestRenderer::Unit::release() {
    if (mState) {
        mDrawUnits.freeBuffer();
        _0c = 0;
        _10 = 0;
        _18 = 0;
        _30 = 0;
        _38 = 0;
        _3d = 0xff;
        _3c = 0xff;
        _3b = 0xff;
        _40 = 0;
        mState = 0;
    }
}

ForestRenderer::ModelBinding::~ModelBinding() {
    release();
}

ForestRenderer::ModelPair::~ModelPair() {
    release();
}

ForestRenderer::ModelDrawObjMgr::~ModelDrawObjMgr() {
    release();
}

ForestRenderer::Item::~Item() {
    delete mUnit;
    mUnit = nullptr;
    _48 = -1;
    _4c = -1;
    _50 = 0;
    _40 = 0;
    mArray.freeBuffer();
}

ForestRenderer::ItemArray::~ItemArray() {
    release();
}

ForestRenderer::ModelResHandle::~ModelResHandle() {
    mHandle.unloadAndResetUnitFlag20000();
}

ForestRenderer::Instance::~Instance() {
    release();
}

ForestRenderer::Unit::~Unit() {
    release();
}

}  // namespace ksys::gfx
