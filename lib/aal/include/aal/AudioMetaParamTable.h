#pragma once

#include <basis/seadTypes.h>

#include "aal/AudioMetaParam.h"

namespace aal {

struct AudioMetaParamTable {
    u32 _00;                   // 0x00
    u32 mSize;                 // 0x04
    u32 mCount;                // 0x08
    AudioMetaParam mParams[];  // 0x0c
};

}  // namespace aal
