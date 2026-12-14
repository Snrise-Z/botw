#include <gsys/gsysSnapshotTexture.h>

#include <gsys/gsysModel.h>

namespace gsys {

void SnapshotTexture::initialize() {
    mIsInitialized = false;
    if (mListNodeOwner) {
        auto* list = mListNodeOwner;
        mListNodeOwner = nullptr;
        list->erase(&mListNode);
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
