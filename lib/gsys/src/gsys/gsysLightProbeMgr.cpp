#include "gsys/gsysLightProbeMgr.h"

#include <math/seadMathCalcCommon.h>

namespace gsys {

LightProbeMgr::Grid::Grid()
    : mAabbMinPos(sead::Vector3f::zero, "aabb_min_pos", this),
      mAabbMaxPos(sead::Vector3f::zero, "aabb_max_pos", this),
      mVoxelStepPos(sead::Vector3f(100.0f, 100.0f, 100.0f), "voxel_step_pos", this),
      mNumVoxels(sead::Vector3f::zero) {}

LightProbeMgr::Grid::~Grid() = default;

void LightProbeMgr::Grid::setup() {
    const sead::Vector3f& min = mAabbMinPos.ref();
    const sead::Vector3f& max = mAabbMaxPos.ref();
    const sead::Vector3f& step = mVoxelStepPos.ref();

    mNumVoxels = sead::Vector3f(sead::Mathf::ceil((max.x - min.x) / step.x),
                                sead::Mathf::ceil((max.y - min.y) / step.y),
                                sead::Mathf::ceil((max.z - min.z) / step.z));

    mBoundBox.setUndef();
    mBoundBox.addPoint(min);
    mBoundBox.addPoint(max);
}

LightProbeMgr::DebugProbeInterp::~DebugProbeInterp() = default;

void LightProbeMgr::DebugProbeInterp::initialize(sead::Heap* heap) {
    if (!heap)
        return;

    mBlock0.startDeclare(1, heap);
    mBlock0.declare_(agl::UniformBlock::Type_Mat44, 1, 0, 1);

    mBlock1.startDeclare(1, heap);
    mBlock1.declare_(agl::UniformBlock::Type_Mat44, 7, 0, 1);

    mBlock0.create(heap, 1, 1);
    mBlock1.create(heap, 1, 1);
}

LightProbeMgr::ProbeVolumeMgr::InitArg::~InitArg() = default;

}  // namespace gsys
