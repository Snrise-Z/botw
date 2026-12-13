#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Entry of the table referenced by AudioMetaHeader::mParamTableOffset.
struct AudioMetaParam {
    u32 mId;     // 0x00
    u32 mValue;  // 0x04
};

}  // namespace aal
