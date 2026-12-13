#include "Game/UI/uiPictureLoader.h"

#include <prim/seadDelegate.h>
#include "KingSystem/Utils/Thread/Task.h"

// The picture loader is used as a task post-run callback; instantiate the delegate so the
// out-of-line copy is emitted even though no decompiled caller uses it yet.
template class sead::Delegate2<uking::ui::PictureLoader, ksys::TaskPostRunResult*,
                               const ksys::TaskPostRunContext&>;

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
