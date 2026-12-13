#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {

/// Runtime "chemical" (element) data attached to an actor. Only the fields needed so far are
/// named; the rest is padding.
class Chemical {
public:
    u8 _0[0xc];  // 0x0
    u32 mFlags;  // 0xc

    u8 _10[0x68 - 0x10];  // 0x10
    u32 mElementType;     // 0x68
    u8 _6c[0xc0 - 0x6c];  // 0x6c
    u8 mElementState;     // 0xc0
};

}  // namespace ksys::act
