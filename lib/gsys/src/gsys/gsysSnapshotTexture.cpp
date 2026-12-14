#include <gsys/gsysSnapshotTexture.h>

#include <gsys/gsysModel.h>

namespace gsys {

void SnapshotTexture::initialize() {
    mIsLinked = false;
    if (mListNodeOwner0) {
        auto* list = mListNodeOwner0;
        mListNodeOwner0 = nullptr;
        list->erase(&mListNode0);
    }
}

bool SnapshotTexture::checkEnableToDraw() {
    return true;
}

void SnapshotTexture::requestDrawAll() {
    for (auto& model : mModels)
        model.requestDraw();
}

}  // namespace gsys
