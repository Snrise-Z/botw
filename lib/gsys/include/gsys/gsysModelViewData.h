#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace agl::cull {
class ViewFrustumCulling;
}

namespace gsys {

/// Per-view, per-shape data used to cull a model unit's render units.
class ModelViewData {
public:
    u16 mShapeIndex;        // 0x00
    u16 mVisibilityMask;    // 0x02
    f32 mDepthThreshold;    // 0x04
    f32 mDistance;          // 0x08
    f32 mMinDepth;          // 0x0c
    f32 mMaxDepth;          // 0x10
    u32 mRenderOptionMask;  // 0x14
    /// The frustum culling data of the shape for each view; indexed by the owning unit's view
    /// index.
    agl::cull::ViewFrustumCulling* mFrustumCulling[2];  // 0x18
    u8 _28[0x3b8 - 0x28];                               // 0x28
};
KSYS_CHECK_SIZE_NX150(ModelViewData, 0x3b8);

}  // namespace gsys
