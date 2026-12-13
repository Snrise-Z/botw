#pragma once

#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// A single entry in the grudge (malice) draw list.
class GrudgeDrawEntry : public sead::hostio::Node {
public:
    GrudgeDrawEntry();
    virtual ~GrudgeDrawEntry();

private:
    void destroyResource_();

    agl::UniformBlock mUniformBlock;        // 0x08
    sead::FormatFixedSafeString<32> mName;  // 0x80
    u8 _b8[0x30];                           // 0xb8
    u64 _e8 = 0x7f7fffff7f7fffffull;        // 0xe8
    u64 _f0 = 0xff7fffff7f7fffffull;        // 0xf0
    u64 _f8 = 0xff7fffffff7fffffull;        // 0xf8
    u64 _100 = 0x00000000bf800000ull;       // 0x100
    u32 _108 = 0;                           // 0x108
    s32 _10c[2] = {-1, -1};                 // 0x10c
    s32 _114[2] = {-1, -1};                 // 0x114
    s32 _11c = -1;                          // 0x11c
    u8 _120 = 0;                            // 0x120
    u8 mOwnsResource = 0;                   // 0x121
    void* mResource = nullptr;              // 0x128
};
KSYS_CHECK_SIZE_NX150(GrudgeDrawEntry, 0x130);

}  // namespace ksys::gfx
