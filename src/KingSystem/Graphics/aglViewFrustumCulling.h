#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Projection;
}

namespace agl::cull {

/// A view frustum used for culling.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with only the members and methods the decompiled callers need.
class ViewFrustumCulling {
public:
    ViewFrustumCulling();
    ~ViewFrustumCulling() = default;

    void update(const sead::Matrix34f& view, const sead::Projection& projection);

    /// True if the given sphere is inside the frustum, ignoring the far plane.
    bool isInsideExceptFar(const sead::Vector3f& pos, float radius, float far) const;

    sead::Matrix34f mViewMatrix;           // 0x000
    sead::Matrix34f mInvViewMatrix;        // 0x030
    sead::Matrix44f mProjectionMatrix;     // 0x060
    sead::Matrix44f mInvProjectionMatrix;  // 0x0a0
    u8 _e0[0xe4 - 0xe0];                   // 0x0e0
    f32 mNearDistance;                     // 0x0e4
    u8 _e8[0xf8 - 0xe8];                   // 0x0e8
    f32 mLodDistanceScale;                 // 0x0f8
    u8 _fc[0x1a4 - 0xfc];                  // 0x0fc
    sead::Vector4f mPlanes[6];             // 0x1a4
    u8 _204[0x18];                         // 0x204
    sead::Vector3f mMin;                   // 0x21c
    sead::Vector3f mMax;                   // 0x228
    bool mIsOrthographic;                  // 0x234
    u8 _235[0x03];                         // 0x235
};

KSYS_CHECK_SIZE_NX150(ViewFrustumCulling, 0x238);

}  // namespace agl::cull
