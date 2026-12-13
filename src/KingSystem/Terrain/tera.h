#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/System/DebugMessage.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::tera {

class Tera {
public:
    Tera(sead::Heap* heap, u32 size);
    ~Tera();

    ksys::DebugMessage& getDebugMessage() { return mDebugMessage; }

    u32 getFlags() const { return mFlags; }

private:
    agl::utl::DebugTexturePage* mDebugTexturePageAperture = nullptr;   // 0x00
    agl::utl::DebugTexturePage* mDebugTexturePageEdit = nullptr;       // 0x08
    agl::utl::DebugTexturePage* mDebugTexturePageResource = nullptr;   // 0x10
    u32 mFlags = 0;                                                    // 0x18
    sead::Buffer<sead::Vector2f> mGrid;                                // 0x20
    u32 _30 = 0;                                                       // 0x30
    u32 _34 = 3;                                                       // 0x34
    u32 _38 = 0;                                                       // 0x38
    u32 _3c = 0x10;                                                    // 0x3c
    u32 _40 = 0;                                                       // 0x40
    f32 _44 = 10.0f;                                                   // 0x44
    s32 _48 = -1;                                                      // 0x48
    s32 _4c = -1;                                                      // 0x4c
    s32 _50 = -1;                                                      // 0x50
    s32 _54 = -1;                                                      // 0x54
    s32 _58 = -1;                                                      // 0x58
    s32 _5c = -1;                                                      // 0x5c
    s32 _60 = -1;                                                      // 0x60
    s32 _64 = 0;                                                       // 0x64
    s32 _68 = 0;                                                       // 0x68
    ksys::DebugMessage mDebugMessage{"tera"};                          // 0x70
    u64 _100 = 0;                                                      // 0x100
    u64 _108 = 0;                                                      // 0x108
    ksys::DebugMessage mFileAccessDebugMessage{"tera - file access"};  // 0x110
    u64 _1a0 = 0;                                                      // 0x1a0
    u64 _1a8 = 0;                                                      // 0x1a8
    f32 _1b0 = -0.57735026f;                                           // 0x1b0
    f32 _1b4 = -0.57735026f;                                           // 0x1b4
    f32 _1b8 = -0.57735026f;                                           // 0x1b8
    u32 _1bc = 0xfe;                                                   // 0x1bc
};

KSYS_CHECK_SIZE_NX150(Tera, 0x1c0);

}  // namespace ksys::tera
