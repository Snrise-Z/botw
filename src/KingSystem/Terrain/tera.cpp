#include "KingSystem/Terrain/tera.h"

#include <heap/seadHeap.h>
#include "KingSystem/Utils/SafeDelete.h"

namespace ksys::tera {

// NON_MATCHING: the same values are written, but the compiler schedules the initial member
// stores in a different order and merges two adjacent boolean writes; only codegen differs.
Tera::Tera(sead::Heap* heap, u32 size) {
    mDebugMessage.color = sead::Color4f(0.6f, 1.0f, 0.8f, 1.0f);
    mDebugMessage._78 = 0.0f;
    mDebugMessage._7c = 0.1f;
    mDebugMessage._80 = 0.3f;
    mDebugMessage._84 = 0.8f;

    mFileAccessDebugMessage.color = sead::Color4f(0.7f, 0.9f, 1.0f, 1.0f);
    mFileAccessDebugMessage._78 = 0.0f;
    mFileAccessDebugMessage._7c = 0.1f;
    mFileAccessDebugMessage._80 = 0.2f;
    mFileAccessDebugMessage._84 = 0.8f;
    mFileAccessDebugMessage.mIsEnabled = false;
    mFileAccessDebugMessage._89 = true;

    if (heap && size) {
        mDebugTexturePageAperture = new (heap, 8) agl::utl::DebugTexturePage();
        mDebugTexturePageResource = new (heap, 8) agl::utl::DebugTexturePage();
        mDebugTexturePageEdit = new (heap, 8) agl::utl::DebugTexturePage();

        mDebugTexturePageAperture->setUp(size, "tera debug - aperture", heap);
        mDebugTexturePageResource->setUp(size, "tera debug - resource", heap);
        mDebugTexturePageEdit->setUp(size, "tera debug - edit", heap);
    }

    if (heap) {
        mGrid.tryAllocBuffer(0x400, heap, 8);
        mGrid.fill(sead::Vector2f::zero);
    }

    mFlags |= 0x4000484;
}

Tera::~Tera() {
    mGrid.freeBuffer();

    if (mDebugTexturePageAperture) {
        mDebugTexturePageAperture->cleanUp();
        util::safeDelete(mDebugTexturePageAperture);
    }

    if (mDebugTexturePageResource) {
        mDebugTexturePageResource->cleanUp();
        util::safeDelete(mDebugTexturePageResource);
    }

    if (mDebugTexturePageEdit) {
        mDebugTexturePageEdit->cleanUp();
        util::safeDelete(mDebugTexturePageEdit);
    }
}

}  // namespace ksys::tera
