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

private:
    u8 _00[0x840];
};

KSYS_CHECK_SIZE_NX150(ShadowMask, 0x840);

}  // namespace agl::sdw
