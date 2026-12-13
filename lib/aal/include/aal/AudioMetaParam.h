#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Entry of the table referenced by AudioMetaHeader::mParamTableOffset.
struct AudioMetaParam {
    u32 _00;  // 0x00
    u32 _04;  // 0x04
};

}  // namespace aal
