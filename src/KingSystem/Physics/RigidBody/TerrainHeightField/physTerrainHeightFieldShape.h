#pragma once

#include <Havok/Physics2012/Collide/Shape/HeightField/SampledHeightField/hkpSampledHeightFieldShape.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

class hkpSampledHeightFieldBaseCinfo;

namespace ksys::tera {
class System;
}

namespace ksys::phys {

/// A sampled height field shape used for terrain.
class TerrainHeightFieldShape : public hkpSampledHeightFieldShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(TerrainHeightFieldShape)

    TerrainHeightFieldShape(const hkpSampledHeightFieldBaseCinfo& cinfo,
                            ksys::tera::System* height_field, const sead::Vector3f& origin,
                            const sead::Vector3f& scale, const sead::Vector3f& extent,
                            const sead::Vector2f& center, u32 is_divided, u32 index, float radius,
                            float cell_size);
    ~TerrainHeightFieldShape() override;

private:
    ksys::tera::System* mHeightField;  // 0x90
    void* mNodeBuffer;                 // 0x98
    sead::Vector3f mOrigin;            // 0xA0
    sead::Vector3f mScale;             // 0xAC
    sead::Vector3f mExtent;            // 0xB8
    sead::Vector2f mCenter;            // 0xC4
    f32 mRadiusSq;                     // 0xCC
    f32 mCellSize;                     // 0xD0
    u32 mIsDivided;                    // 0xD4
    u32 mIndex;                        // 0xD8
};
KSYS_CHECK_SIZE_NX150(TerrainHeightFieldShape, 0xE0);

/// A sampled height field shape used for water.
class TerrainWaterHeightFieldShape : public TerrainHeightFieldShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(TerrainWaterHeightFieldShape)

    TerrainWaterHeightFieldShape(const hkpSampledHeightFieldBaseCinfo& cinfo,
                                 ksys::tera::System* height_field, const sead::Vector3f& origin,
                                 const sead::Vector3f& scale, const sead::Vector3f& extent,
                                 const sead::Vector2f& center, u32 is_divided, u32 index,
                                 float radius, float cell_size);
    ~TerrainWaterHeightFieldShape() override;
};

}  // namespace ksys::phys
