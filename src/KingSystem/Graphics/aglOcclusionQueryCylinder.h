#pragma once

#include <math/seadVector.h>
#include "KingSystem/Graphics/aglOcclusionQuery.h"
#include "KingSystem/Utils/Types.h"

namespace agl::cull {

/// An occlusion query that culls a cylinder: the segment that starts at mStart and has the radius
/// mRadius and the height mHeight.
class OcclusionQueryCylinder : public OcclusionQuery {
    SEAD_RTTI_OVERRIDE(OcclusionQueryCylinder, OcclusionQuery)

public:
    OcclusionQueryCylinder();
    ~OcclusionQueryCylinder() override;

    s32 getType() const override;

    void calcGPU(UniformBlock* block, s32 index) const override;
    bool isInside_(const sead::Vector3f& pos) const override;
    void loadTypeData(DrawContext* draw_context, const UniformBlock& block) const override;
    void drawIndexStream(DrawContext* draw_context, s32 quality, const UniformBlock& block,
                         s32 index) const override;

    sead::Vector3f mStart;  // 0x78
    f32 mRadius;            // 0x84
    f32 mHeight;            // 0x88
};

KSYS_CHECK_SIZE_NX150(OcclusionQueryCylinder, 0x90);

}  // namespace agl::cull
