#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

class Layout;

/// The arguments a layout is built with. Only the fields the decompiled eui code reads are
/// modelled here.
struct BuildArgSet {
    u8 _00[0x10];                  // 0x00
    u64 _10;                       // 0x10
    void* _18;                     // 0x18
    Layout* mLayout;               // 0x20
    u64 _28;                       // 0x28
    void* _30;                     // 0x30
    void* _38;                     // 0x38
    u8 mFlags;                     // 0x40
    u8 _41[0xf];                   // 0x41
    void* _50;                     // 0x50
    const void* mExtUserDataList;  // 0x60
    u64 _68;                       // 0x68
};

}  // namespace nn::ui2d
