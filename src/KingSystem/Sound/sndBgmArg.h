#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>

namespace ksys::snd {

/// Argument used to construct a Bgm instance.
struct BgmArg {
    u32 type;          // 0x00
    u32 _4;            // 0x04
    sead::Heap* heap;  // 0x08
};

}  // namespace ksys::snd
