#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::reaction {

/// Holds the xlink sound-link handles that belong to a single emitter and fades them on shutdown.
class SLinkEmitter {
public:
    SLinkEmitter();
    virtual ~SLinkEmitter();

    /// Fades every active handle and returns its node to the internal pool.
    void clear();

private:
    /* 0x08 */ u8 _08[0x50] = {};
    /* 0x58 */ sead::FixedSafeString<64> mName;
    /* 0xb0 */ u64 _b0 = 0;
};
KSYS_CHECK_SIZE_NX150(SLinkEmitter, 0xb8);

}  // namespace ksys::reaction
