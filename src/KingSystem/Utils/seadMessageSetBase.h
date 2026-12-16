#pragma once

#include <prim/seadMessageSetBase.h>

#include "KingSystem/Utils/Types.h"

// sead::MessageSet<T> is used by the game but is missing from the pinned sead submodule. Keep it
// here until sead gains it upstream.

namespace sead {

template <typename T>
class MessageSet : public MessageSetBase {
public:
    /// A tag embedded in a message string, e.g. a grammar or system tag.
    struct TagInfo {
        u16 escape;  // 0x00
        u16 code;    // 0x02
        u16 type;    // 0x04
        u16 length;  // 0x06
        u8 data[];   // 0x08
    };
};

}  // namespace sead
