#include "Game/UI/uiPictureLoader.h"

namespace uking::ui {

// NON_MATCHING: the compiler places the store of mSuffix's vtable pointer after loading that
// vtable instead of before it; instruction scheduling only.
PictureLoader::LoadArg::LoadArg() = default;

PictureLoader::LoadArg::~LoadArg() {
    mPath.clear();
    mName.clear();
    mSuffix = sead::SafeString();
    _c8 = 8;
    _cc = 0;
    _d0 = 100;
}

}  // namespace uking::ui
