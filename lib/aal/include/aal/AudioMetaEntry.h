#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Entry of the hash table referenced by AudioMetaHeader::mEntryTableOffset.
struct AudioMetaEntry {
    u32 _00;  // 0x00
    u32 _04;  // 0x04
    u32 _08;  // 0x08
    u32 _0c;  // 0x0c
};

}  // namespace aal
