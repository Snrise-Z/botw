#include <gsys/gsysSnapshotTextureMgr.h>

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

void SnapshotTextureMgr::setRenderQueue(ModelRenderQueue* opaque_queue,
                                        ModelRenderQueue* xlu_queue) {
    mOpaqueQueue = opaque_queue;
    mXluQueue = xlu_queue;
}

}  // namespace gsys
