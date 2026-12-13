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
    agl::utl::DebugTexturePage* mDebugTexturePageAperture = nullptr;  // 0x00
    agl::utl::DebugTexturePage* mDebugTexturePageEdit = nullptr;      // 0x08
    agl::utl::DebugTexturePage* mDebugTexturePageResource = nullptr;  // 0x10
    u32 mFlags = 0;                                                   // 0x18
    // Secondary flag word; the terrain code tests individual bits as boolean options.
    u32 mStateFlags = 0;                 // 0x1c
    sead::Buffer<sead::Vector2f> mGrid;  // 0x20
    /// Cursor into mGrid; the grid is used as a ring buffer.
    u32 mGridWriteIndex = 0;  // 0x30
    u32 _34 = 3;              // 0x34
    u32 _38 = 0;              // 0x38
    u32 _3c = 0x10;           // 0x3c
    u32 _40 = 0;              // 0x40
    f32 _44 = 10.0f;          // 0x44
    // Per-level clamp values read by the terrain renderers; -1 disables the clamp.
    s32 mLevelLimit0 = -1;                                             // 0x48
    s32 mLevelLimit1 = -1;                                             // 0x4c
    s32 mLevelLimit2 = -1;                                             // 0x50
    s32 mLevelLimit3 = -1;                                             // 0x54
    s32 mLevelLimit4 = -1;                                             // 0x58
    s32 mLevelLimit5 = -1;                                             // 0x5c
    s32 mLevelLimit6 = -1;                                             // 0x60
    s32 _64 = 0;                                                       // 0x64
    s32 _68 = 0;                                                       // 0x68
    ksys::DebugMessage mDebugMessage{"tera"};                          // 0x70
    u64 _100 = 0;                                                      // 0x100
    u64 _108 = 0;                                                      // 0x108
    ksys::DebugMessage mFileAccessDebugMessage{"tera - file access"};  // 0x110
    u64 _1a0 = 0;                                                      // 0x1a0
    u64 _1a8 = 0;                                                      // 0x1a8
    /// Direction copied from the render manager and passed to the terrain node group shaders.
    sead::Vector3f mLightDirection{-0.57735026f, -0.57735026f, -0.57735026f};  // 0x1b0
    u32 mRenderFlags = 0xfe;                                                   // 0x1bc
};

KSYS_CHECK_SIZE_NX150(Tera, 0x1c0);

}  // namespace ksys::tera
