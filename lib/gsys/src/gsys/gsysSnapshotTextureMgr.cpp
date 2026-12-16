#include <gsys/gsysSnapshotTextureMgr.h>

#include <common/aglTextureData.h>
#include <gfx/seadGraphics.h>
#include <math/seadMathCalcCommon.h>

#include <gsys/gsysModelRenderQueue.h>
#include <gsys/gsysSnapshotTexture.h>

namespace gsys {

// NON_MATCHING: the compiler expands the implicit default constructor of the repository's
// partial agl::env::EnvObjMgr model (base construction plus a vtable store) inline instead of
// calling it, which makes this constructor 16 bytes larger. The constructed objects are identical.
SnapshotTextureMgr::SnapshotTextureMgr() {}

void SnapshotTextureMgr::updateGPU() {
    if (mEnabled) {
        mLightMapMgr.updateGPU();
        mLightMapMgr.updateViewGPU(0, true, mCamera.getMatrix());
    }
}

void SnapshotTextureMgr::entry(SnapshotTexture* texture) {
    texture->initialize();

    SnapshotTextureList* list = &mTextureList;
    sead::ListNode* node = &texture->mListNode0;
    if (texture->mListNodeOwner0) {
        auto* owner = texture->mListNodeOwner0;
        texture->mListNodeOwner0 = nullptr;
        owner->erase(node);
    }
    texture->mListNodeOwner0 = list;
    list->pushBack(node);

    if (texture->mMgr == nullptr) {
        list = &mOwnedList;
        node = &texture->mListNode1;
        if (texture->mListNodeOwner1) {
            auto* owner = texture->mListNodeOwner1;
            texture->mListNodeOwner1 = nullptr;
            owner->erase(node);
        }
        texture->mListNodeOwner1 = list;
        list->pushBack(node);
        texture->mMgr = this;
    }
}

void SnapshotTextureMgr::setUpViewInfo(const SnapshotTexture* texture) {
    const agl::TextureData* texture_data = texture->mTextureData;
    const u32 width = texture_data->getWidth();
    const s32 min_height = texture_data->getMinHeight_();

    if (texture->mUseDirectView) {
        mProjection.setProjectionMatrix(texture->mDirectProjectionMatrix,
                                        sead::Graphics::cDevicePosture_Same);
        mCamera.setMatrix(texture->mDirectViewMatrix);
    } else {
        const u32 height =
            sead::Mathi::max(min_height, static_cast<s32>(texture_data->getHeight()));
        const f32 aspect = static_cast<f32>(sead::Mathu::max(width, 1u)) / static_cast<f32>(height);

        sead::PerspectiveProjection projection;
        projection.set(texture->mNear, texture->mFar, texture->mFovyRad, aspect);
        mProjection.setProjectionMatrix(projection.getProjectionMatrix(),
                                        sead::Graphics::cDevicePosture_Same);
        mCamera.setMatrix(texture->mCamera.getMatrix());
    }

    mCamera.updateViewMatrix();
}

void SnapshotTextureMgr::setRenderQueue(ModelRenderQueue* opaque_queue,
                                        ModelRenderQueue* xlu_queue) {
    mOpaqueQueue = opaque_queue;
    mXluQueue = xlu_queue;
}

}  // namespace gsys
