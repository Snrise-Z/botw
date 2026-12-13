#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

class Heap;

/// Base class of a localized message set.
class MessageSetBase {
public:
    virtual ~MessageSetBase();

    bool initialize(void* data, sead::Heap* heap);
    void finalize();

    void* mMessage;  // 0x08
    s32 mTextNum;    // 0x10
};
KSYS_CHECK_SIZE_NX150(MessageSetBase, 0x18);

}  // namespace sead
