#pragma once

#include <math/seadBoundBox.h>
#include "KingSystem/Graphics/aglOcclusionQuery.h"
#include "KingSystem/Utils/Types.h"

namespace agl::cull {

/// An occlusion query that culls an axis-aligned bound box.
class OcclusionQueryBoundBox3f : public OcclusionQuery {
public:
    ~OcclusionQueryBoundBox3f() override;
    s32 getType() const override;

    sead::BoundBox3f mBounds;  // 0x78
};

KSYS_CHECK_SIZE_NX150(OcclusionQueryBoundBox3f, 0x90);

}  // namespace agl::cull
