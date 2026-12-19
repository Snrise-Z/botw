#pragma once

#include <math/seadSphere.h>
#include <math/seadVector.h>
#include "KingSystem/Graphics/aglOcclusionQuery.h"
#include "KingSystem/Utils/Types.h"

namespace agl::cull {

/// An occlusion query that culls a sphere.
class OcclusionQuerySphere3f : public OcclusionQuery {
public:
    ~OcclusionQuerySphere3f() override;
    s32 getType() const override;

    sead::Sphere<sead::Vector3f> mSphere;  // 0x78
};

KSYS_CHECK_SIZE_NX150(OcclusionQuerySphere3f, 0x88);
static_assert(offsetof(OcclusionQuerySphere3f, mSphere) == 0x78,
              "OcclusionQuerySphere3f sphere offset mismatch");

}  // namespace agl::cull
