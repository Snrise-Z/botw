#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl::utl {

/// A page of debug textures.
class DebugTexturePage : public sead::IDisposer, public sead::hostio::Node {
public:
    DebugTexturePage();
    ~DebugTexturePage() override { cleanUp(); }

    void setUp(u32 size, const sead::SafeString& name, sead::Heap* heap);
    void cleanUp();

private:
    u64 _28;                           // 0x28
    u64 _30;                           // 0x30
    DebugTexturePage* mSelf;           // 0x38
    u64 _40;                           // 0x40
    sead::FixedSafeString<128> mName;  // 0x48
    sead::FixedSafeString<128> _e0;    // 0xe0
    sead::FixedSafeString<128> _178;   // 0x178
    u8 _210;                           // 0x210
    u32 _214;                          // 0x214
    u32 _218;                          // 0x218
    u64 _220;                          // 0x220
    bool mEnable;                      // 0x228
    bool _229;                         // 0x229
    bool _22a;                         // 0x22a
    u32 _22c;                          // 0x22c
    u32 _230;                          // 0x230
    u64 _238;                          // 0x238
};

KSYS_CHECK_SIZE_NX150(DebugTexturePage, 0x240);

}  // namespace agl::utl
