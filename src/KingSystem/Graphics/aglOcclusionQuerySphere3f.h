#pragma once

#include <math/seadVector.h>
#include "KingSystem/Graphics/aglOcclusionQuery.h"
#include "KingSystem/Utils/Types.h"

namespace agl::cull {

/// An occlusion query that culls a sphere.
class OcclusionQuerySphere3f : public OcclusionQuery {
public:
    ~OcclusionQuerySphere3f() override;
    s32 getType() const override;

    sead::Vector3f mCenter;  // 0x78
    f32 mRadius;             // 0x84
};

KSYS_CHECK_SIZE_NX150(OcclusionQuerySphere3f, 0x88);

}  // namespace agl::cull
