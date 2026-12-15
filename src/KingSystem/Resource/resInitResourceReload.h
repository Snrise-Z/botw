#pragma once

#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

/// Holds the resource paths that are reloaded during initialization. All members are still
/// unnamed.
class InitResourceReload {
public:
    InitResourceReload();

    /// Whether the resource reload pass has finished.
    bool isReloadFinished() const { return mReloadFinished != 0; }

    /// A node of the pool that backs the internal pointer array.
    struct Node {
        Node* mNext;   // 0x00
        u8 _08[0x90];  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(Node, 0x98);

private:
    sead::FixedSafeString<128> _0;           // 0x00
    sead::FixedSafeString<128> _98;          // 0x98
    sead::FixedSafeString<128> _130;         // 0x130
    sead::FixedSafeString<128> _1c8;         // 0x1c8
    sead::FixedSafeString<128> _260;         // 0x260
    sead::FixedSafeString<128> _2f8;         // 0x2f8
    sead::FixedSafeString<128> _390;         // 0x390
    sead::FixedSafeString<128> _428;         // 0x428
    void* _4c0[4];                           // 0x4c0
    sead::FixedSafeString<128> _4e0[0x100];  // 0x4e0
    sead::PtrArrayImpl _9ce0;                // 0x9ce0
    void* _9cf0 = nullptr;                   // 0x9cf0
    void* _9cf8 = nullptr;                   // 0x9cf8
    Node _9d00[0x100];                       // 0x9d00
    void* _13500[0x100];                     // 0x13500
    u32 _13d00;                              // 0x13d00
    u32 _13d04;                              // 0x13d04
    u8 _13d08;        // 0x13d08
    u8 mReloadFinished;  // 0x13d09
};
KSYS_CHECK_SIZE_NX150(InitResourceReload, 0x13d10);

}  // namespace ksys::res
