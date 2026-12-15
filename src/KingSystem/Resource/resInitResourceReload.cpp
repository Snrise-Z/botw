#include "KingSystem/Resource/resInitResourceReload.h"

namespace ksys::res {

// NON_MATCHING: identical control flow and results; clang keeps the address of mFreeList in a
// register and computes the pending-reload buffer address from `this` instead of from the node
// array, so the function is one instruction longer.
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
        mReloadPathCounts[i] = 0;
}

}  // namespace ksys::res
