#include "KingSystem/Resource/resInitResourceReload.h"

namespace ksys::res {

// NON_MATCHING: identical control flow and results; clang materialises one extra address
// computation for the mNodePool/mFreeList stores instead of using a register-offset store, so the
// function is one instruction longer.
InitResourceReload::InitResourceReload() {
    mNodePool = mNodes;

    for (u32 i = 0; i < 0xff; ++i)
        mNodes[i].mNext = &mNodes[i + 1];
    mNodes[0xff].mNext = nullptr;

    mFreeList = mNodes;
    mPendingReloads.setBuffer(0x100, mPendingReloadPtrs);

    mReloadCount = 0;
    mEnabled = true;
    mReloadMessageTimer = 0;
    mReloadPending = false;

    for (u32 i = 0; i < 8; ++i)
        mReloadPathCount[i] = 0;
}

}  // namespace ksys::res
