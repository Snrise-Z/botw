#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRenderQueue.h"
#include "gsys/gsysXluZPrePass.h"

namespace agl::cull {
class ViewFrustumCulling;
}

namespace nn::g3d {
class ViewVolume;
}

namespace gsys {

/// Per-view data used to cull and queue a model unit's render units.
class ModelViewData {
public:
    /// The index of the view this entry holds the data of.
    u16 mViewIndex;         // 0x00
    u16 mVisibilityMask;    // 0x02
    f32 mDepthThreshold;    // 0x04
    f32 mDistance;          // 0x08
    f32 mMinDepth;          // 0x0c
    f32 mMaxDepth;          // 0x10
    u32 mRenderOptionMask;  // 0x14
    /// The frustum culling objects of the view, indexed by the owning unit's frustum culling
    /// index.
    agl::cull::ViewFrustumCulling* mFrustumCulling[26];  // 0x18
    /// The view volumes that belong to the frustum culling objects, indexed like mFrustumCulling.
    nn::g3d::ViewVolume* mViewVolumes[26];  // 0xe8
    /// The render queues of the view; indexed by ModelSceneContext::QueueType.
    ModelRenderQueue mRenderQueues[5];  // 0x1b8
    /// The translucent z pre-pass of the view.
    XluZPrePass mXluZPrePass;  // 0x2f8
    u8 _3a0[0x3b8 - 0x3a0];    // 0x3a0
};
KSYS_CHECK_SIZE_NX150(ModelViewData, 0x3b8);

}  // namespace gsys
