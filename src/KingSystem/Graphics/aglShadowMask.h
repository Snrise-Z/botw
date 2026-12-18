#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl::sdw {

/// A shadow mask buffer.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the size and interface the decompiled callers need.
class ShadowMask {
public:
    ShadowMask();
    void initialize(int cascade_num, int size, sead::Heap* heap);

    /// Flags selecting the shadow mask pass; bit 0 enables it and bits 1-2 select the variant.
    u32 getFlags() const { return mFlags; }

private:
    u8 _00[0x5d0];           // 0x000
    u32 mFlags;              // 0x5d0
    u8 _5d4[0x840 - 0x5d4];  // 0x5d4
};

KSYS_CHECK_SIZE_NX150(ShadowMask, 0x840);

}  // namespace agl::sdw
