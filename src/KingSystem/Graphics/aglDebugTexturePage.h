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

private:
    // Intrusive list node and owning list, like agl::utl::DebugTexture.
    sead::ListNode mListNode;    // 0x28
    DebugTexturePage* mSelf;     // 0x38
    sead::ListImpl* mOwnerList;  // 0x40

    // Names of the page and of the resources used to draw its textures. They are
    // only filled in by setUp, which the shipped build compiles to an empty body.
    sead::FixedSafeString<128> mName;         // 0x48
    sead::FixedSafeString<128> mShaderName;   // 0xe0
    sead::FixedSafeString<128> mTextureName;  // 0x178

    bool mIsAllocated;            // 0x210
    s32 mNumTextures;             // 0x214
    s32 mNumTexturesMax;          // 0x218
    DebugTexture* mTextures;      // 0x220
    bool mEnable;                 // 0x228
    bool mIsHalfAllocated;        // 0x229
    bool mIsHalfEnabled;          // 0x22a
    s32 mNumHalfTextures;         // 0x22c
    s32 mNumHalfTexturesMax;      // 0x230
    DebugTexture* mHalfTextures;  // 0x238
};

KSYS_CHECK_SIZE_NX150(DebugTexturePage, 0x240);

}  // namespace agl::utl
