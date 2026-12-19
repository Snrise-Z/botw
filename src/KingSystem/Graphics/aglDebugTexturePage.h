#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl::utl {

class DebugTexture;

/// A page of debug textures.
class DebugTexturePage : public sead::IDisposer, public sead::hostio::Node {
public:
    DebugTexturePage();
    ~DebugTexturePage() override { cleanUp(); }

    void setUp(u32 size, const sead::SafeString& name, sead::Heap* heap);
    void cleanUp();

    bool isAllocated() const { return mIsAllocated; }

private:
    // The constructor is implemented in the lib/agl submodule, so it still initialises the fields
    // through their historical `_NN` names. The anonymous unions expose a meaningful name for the
    // same storage; the layout and class size are unchanged.
    union {
        sead::ListNode mListNode;  // 0x28
        struct {
            u64 _28;
            u64 _30;
        };
    };
    DebugTexturePage* mSelf;  // 0x38
    union {
        sead::ListImpl* mOwnerList;  // 0x40
        u64 _40;
    };
    sead::FixedSafeString<128> mName;  // 0x48
    union {
        sead::FixedSafeString<128> mShaderName;  // 0xe0
        sead::FixedSafeString<128> _e0;
    };
    union {
        sead::FixedSafeString<128> mTextureName;  // 0x178
        sead::FixedSafeString<128> _178;
    };
    union {
        bool mIsAllocated;  // 0x210
        u8 _210;
    };
    union {
        s32 mNumTextures;  // 0x214
        u32 _214;
    };
    union {
        s32 mNumTexturesMax;  // 0x218
        u32 _218;
    };
    union {
        DebugTexture* mTextures;  // 0x220
        u64 _220;
    };
    bool mEnable;  // 0x228
    union {
        bool mIsHalfAllocated;  // 0x229
        u8 _229;
    };
    union {
        bool mIsHalfEnabled;  // 0x22a
        u8 _22a;
    };
    union {
        s32 mNumHalfTextures;  // 0x22c
        u32 _22c;
    };
    union {
        s32 mNumHalfTexturesMax;  // 0x230
        u32 _230;
    };
    union {
        DebugTexture* mHalfTextures;  // 0x238
        u64 _238;
    };
};

KSYS_CHECK_SIZE_NX150(DebugTexturePage, 0x240);

}  // namespace agl::utl
