#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl::sdw {

/// The shadow pre-pass buffer.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the size and interface the decompiled callers need.
class ShadowPrePass {
public:
    ShadowPrePass();
    void initialize(int cascade_num, sead::Heap* heap);

private:
    u8 _00[0x7f8];
};

KSYS_CHECK_SIZE_NX150(ShadowPrePass, 0x7f8);

}  // namespace agl::sdw
