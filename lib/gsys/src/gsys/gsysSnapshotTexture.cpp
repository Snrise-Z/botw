#include <gsys/gsysSnapshotTexture.h>

#include <gsys/gsysModel.h>
#include <gsys/gsysSnapshotTextureMgr.h>

namespace gsys {

void SnapshotTexture::initialize() {
    mIsLinked = false;
    if (mListNodeOwner0) {
        auto* list = mListNodeOwner0;
        mListNodeOwner0 = nullptr;
        list->erase(&mListNode0);
    }
}

void SnapshotTexture::retake() {
    mMgr->entry(this);
    mCamera.setPos(mPos);
    mCamera.setAt(mAt);
    mCamera.updateViewMatrix();
}

bool SnapshotTexture::checkEnableToDraw() {
    return true;
}

void SnapshotTexture::requestDrawAll() {
    for (auto& model : mModels)
        model.requestDraw();
}

}  // namespace gsys
