#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace agl::cull {

/// A view frustum used for culling.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the size the decompiled callers need.
class ViewFrustumCulling {
public:
    ViewFrustumCulling();
    ~ViewFrustumCulling() = default;

private:
    u8 _0[0x238];
};

KSYS_CHECK_SIZE_NX150(ViewFrustumCulling, 0x238);

}  // namespace agl::cull
