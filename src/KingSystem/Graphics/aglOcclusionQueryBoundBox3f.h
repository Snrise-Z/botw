#pragma once

#include <math/seadBoundBox.h>
#include "KingSystem/Graphics/aglOcclusionQuery.h"
#include "KingSystem/Utils/Types.h"

namespace agl::cull {

/// An occlusion query that culls an axis-aligned bound box.
class OcclusionQueryBoundBox3f : public OcclusionQuery {
    SEAD_RTTI_OVERRIDE(OcclusionQueryBoundBox3f, OcclusionQuery)

public:
    s32 getType() const override;
    ~OcclusionQueryBoundBox3f() override;

    void calcGPU(UniformBlock* block, s32 index) const override;
    bool isInside_(const sead::Vector3f& pos) const override;
    void loadTypeData(DrawContext* draw_context, const UniformBlock& block) const override;
    void drawIndexStream(DrawContext* draw_context, s32 quality, const UniformBlock& block,
                         s32 index) const override;

    sead::BoundBox3f mBounds;  // 0x78
};

KSYS_CHECK_SIZE_NX150(OcclusionQueryBoundBox3f, 0x90);

}  // namespace agl::cull
