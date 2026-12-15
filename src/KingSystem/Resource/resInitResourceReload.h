#pragma once

#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

/// Manages the resource paths that are hot-reloaded during initialization.
///
/// The reload requests are backed by a pool of nodes; each node is a sead::FixedSafeString<128>
/// when it is in use and stores the link to the next free node while it is free.
class InitResourceReload {
public:
    InitResourceReload();

    /// Whether a reload of the initialization resources is still pending.
    bool isReloadPending() const { return mReloadPending != 0; }

    /// A node of the reload request pool.
    struct Node {
        Node* mNext;   // 0x00
        u8 _08[0x90];  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(Node, 0x98);

private:
    sead::FixedSafeString<128> mReloadPaths[8];        // 0x00
    s32 mReloadPathCounts[8];                          // 0x4c0
    sead::FixedSafeString<128> mResourcePaths[0x100];  // 0x4e0
    sead::PtrArrayImpl mPendingReloads;                // 0x9ce0
    Node* mNodePool = nullptr;                         // 0x9cf0
    Node* mFreeList = nullptr;                         // 0x9cf8
    Node mNodes[0x100];                                // 0x9d00
    Node* mPendingReloadPtrs[0x100];                   // 0x13500
    s32 mReloadMessageTimer;                           // 0x13d00
    s32 mReloadCount;                                  // 0x13d04
    bool mEnabled;                                     // 0x13d08
    bool mReloadPending;                               // 0x13d09
};
KSYS_CHECK_SIZE_NX150(InitResourceReload, 0x13d10);

}  // namespace ksys::res
