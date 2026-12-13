#pragma once

#include <basis/seadTypes.h>

namespace ksys::tera {

// An element of a ResourceHolder's unit list.
class HeldUnit {
public:
    u8 _0[8];     // 0x00
    u8 mFlags;    // 0x08
    u8 _9[0x38];  // 0x09
    u8 mId;       // 0x41
};

}  // namespace ksys::tera
