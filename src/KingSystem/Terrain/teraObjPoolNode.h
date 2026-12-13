#pragma once

#include <basis/seadTypes.h>

namespace ksys {

/// A node of an ObjPool.
struct ObjPoolNode {
    u64 mKey;    // 0x00
    u32 mValue;  // 0x08
};

}  // namespace ksys
