#pragma once

#include <basis/seadTypes.h>

#include "aal/AudioMetaEntry.h"

namespace aal {

struct AudioMetaEntryTable {
    u32 _00;                    // 0x00
    u32 mSize;                  // 0x04
    u32 mCount;                 // 0x08
    AudioMetaEntry mEntries[];  // 0x0c
};

}  // namespace aal
