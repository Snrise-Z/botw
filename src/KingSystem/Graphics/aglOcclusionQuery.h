#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace agl::cull {

/// An occlusion query.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the size and interface the decompiled callers need.
class OcclusionQuery {
public:
    OcclusionQuery();
    ~OcclusionQuery();

private:
    u8 _0[0x90];
};

KSYS_CHECK_SIZE_NX150(OcclusionQuery, 0x90);

}  // namespace agl::cull
