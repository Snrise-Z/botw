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
    // Default (undefined) bound box and its bounding radius, stored as raw bit patterns so that
    // the constructor materialises the constants exactly like the original.
    u64 mBoundBox0 = 0x7f7fffff7f7fffffull;       // 0xe8
    u64 mBoundBox1 = 0xff7fffff7f7fffffull;       // 0xf0
    u64 mBoundBox2 = 0xff7fffffff7fffffull;       // 0xf8
    u64 mBoundingRadius = 0x00000000bf800000ull;  // 0x100
    u32 _108 = 0;                                 // 0x108
    // Entry parameters. mModelIndex selects the model in the renderer's model table; mId is used
    // to build mName. The remaining fields are only written by the (not yet decompiled)
    // GrudgeDrawEntry initialiser, so their exact meaning is still unknown.
    s32 mModelIndex = -1;       // 0x10c
    s32 mId = -1;               // 0x110
    s32 mType = -1;             // 0x114
    s32 mMode = -1;             // 0x118
    s32 mParentId = -1;         // 0x11c
    u8 mFlags = 0;              // 0x120
    u8 mOwnsResource = 0;       // 0x121
    void* mResource = nullptr;  // 0x128
};
KSYS_CHECK_SIZE_NX150(GrudgeDrawEntry, 0x130);

}  // namespace ksys::gfx
