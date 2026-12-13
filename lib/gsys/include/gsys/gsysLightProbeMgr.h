#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterObj.h>
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace gsys {

/// Manages light probes (spherical-harmonics data used for indirect lighting).
class LightProbeMgr {
public:
    /// A regular grid of probe voxels defined by the model parameters.
    class Grid : public agl::utl::IParameterObj {
    public:
        Grid();
        ~Grid() override;

        /// Recomputes the voxel counts and the (clamped) bounds from the parameters.
        void setup();

    private:
        agl::utl::Parameter<sead::Vector3f> mAabbMinPos;    // 0x30  "aabb_min_pos"
        agl::utl::Parameter<sead::Vector3f> mAabbMaxPos;    // 0x58  "aabb_max_pos"
        agl::utl::Parameter<sead::Vector3f> mVoxelStepPos;  // 0x80  "voxel_step_pos"
        sead::Vector3f mNumVoxels;                          // 0xa8
        sead::BoundBox3f mBoundBox;                         // 0xb4
    };
    KSYS_CHECK_SIZE_NX150(Grid, 0xd0);

    /// Interpolates between two probe volumes. The debug-only implementation, so its uniform
    /// buffers are declared directly.
    class DebugProbeInterp : public sead::hostio::Node {
    public:
        virtual ~DebugProbeInterp();

        void initialize(sead::Heap* heap);

    private:
        u8 _8[0x18];                // 0x08
        agl::UniformBlock mBlock0;  // 0x20
        agl::UniformBlock mBlock1;  // 0x98
    };
    KSYS_CHECK_SIZE_NX150(DebugProbeInterp, 0x110);

    class ProbeVolumeMgr {
    public:
        /// Parameters used to create the probe volumes.
        class InitArg {
        public:
            virtual ~InitArg();

            sead::Vector3f mAabbMinPos{-1000.0f, -1000.0f, -1000.0f};  // 0x08
            sead::Vector3f mAabbMaxPos{1000.0f, 1000.0f, 1000.0f};     // 0x14
            sead::Vector3f mVoxelStepPos{100.0f, 100.0f, 100.0f};      // 0x20
            u32 mNumVolumes = 256;                                     // 0x2c
        };
        KSYS_CHECK_SIZE_NX150(InitArg, 0x30);
    };
};

}  // namespace gsys
