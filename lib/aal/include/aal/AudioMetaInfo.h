#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Per-asset record in the "AMTA" info table.
struct AudioMetaInfo {
    u32 _00;             // 0x00
    u32 _04;             // 0x04
    u32 mStringOffset;   // 0x08
    u32 _0c;             // 0x0c
    u8 mCategory;        // 0x10
    u8 _11;              // 0x11
    u8 _12;              // 0x12
    u8 mFlags;           // 0x13
    u32 _14;             // 0x14
    u32 _18;             // 0x18
    u32 _1c;             // 0x1c
    u32 _20;             // 0x20
    u32 _24;             // 0x24
    u32 _28[16];         // 0x28
    f32 mAmplitudePeak;  // 0x68
};

}  // namespace aal
