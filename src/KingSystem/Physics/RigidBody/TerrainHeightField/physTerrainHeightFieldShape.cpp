#include "KingSystem/Physics/RigidBody/TerrainHeightField/physTerrainHeightFieldShape.h"
#include <Havok/Physics2012/Collide/Shape/HeightField/SampledHeightField/hkpSampledHeightFieldBaseCinfo.h>

namespace ksys::phys {

// NON_MATCHING: identical semantics; clang schedules the two halves of the doubled scale vector
// and the m_heightCenter store in a different order than the original.
TerrainHeightFieldShape::TerrainHeightFieldShape(const hkpSampledHeightFieldBaseCinfo& cinfo,
                                                 void* height_field, const sead::Vector3f& origin,
                                                 const sead::Vector3f& scale,
                                                 const sead::Vector3f& extent,
                                                 const sead::Vector2f& center, u32 a, u32 b,
                                                 float radius, float cell_size)
    : hkpSampledHeightFieldShape(cinfo), mHeightField(height_field), mNodeBuffer(nullptr),
      mOrigin(origin), mScale(scale), mExtent(extent), mCenter(center) {
    mRadiusSq = radius > 0.0f ? radius * radius : 0.0f;
    mCellSize = cell_size;
    _d4 = a;
    _d8 = b;
    m_heightCenter = 0.0f;
    m_extents.set(scale.x * 2.0f, scale.y * 2.0f, scale.z * 2.0f, 0.0f);
}

TerrainHeightFieldShape::~TerrainHeightFieldShape() = default;

// NON_MATCHING: identical semantics; only instruction scheduling differs (placement of the
// zero-vector constant and the vtable store relative to the scale vector computation).
TerrainWaterHeightFieldShape::TerrainWaterHeightFieldShape(
    const hkpSampledHeightFieldBaseCinfo& cinfo, void* height_field, const sead::Vector3f& origin,
    const sead::Vector3f& scale, const sead::Vector3f& extent, const sead::Vector2f& center, u32 a,
    u32 b, float radius, float cell_size)
    : TerrainHeightFieldShape(cinfo, height_field, origin, scale, extent, center, a, b, 0.0f,
                              cell_size) {}

TerrainWaterHeightFieldShape::~TerrainWaterHeightFieldShape() = default;

}  // namespace ksys::phys
