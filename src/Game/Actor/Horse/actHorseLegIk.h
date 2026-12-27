#pragma once

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class TwoBoneIk;
}

namespace uking::act {

/// Adjusts the four hooves to the ground, in front left, front right, rear left, rear right order.
class HorseLegIk {
public:
    /// Destroys the solvers and their model handles before releasing the per-leg buffers.
    void destroy();

private:
    HorseLegIk() = default;
    virtual ~HorseLegIk();

    struct IkBoneChain {
        ~IkBoneChain() {
            keys.freeBuffer();
            matrices.freeBuffer();
        }

        gsys::Model* model = nullptr;
        sead::Buffer<gsys::BoneAccessKey> keys;
        sead::Buffer<sead::Matrix34f> matrices;
    };
    KSYS_CHECK_SIZE_NX150(IkBoneChain, 0x28);

    /* 0x008 */ sead::SafeArray<ksys::phys::TwoBoneIk*, 4> mSolvers{};
    /* 0x028 */ sead::SafeArray<f32, 4> mPositionWeights{};
    /* 0x038 */ sead::SafeArray<f32, 4> mRotationWeights{};
    /* 0x048 */ sead::SafeArray<sead::Vector3f, 4> mRotationAxes{};
    /* 0x078 */ sead::SafeArray<f32, 4> mDefaultAngles{};
    /* 0x088 */ sead::SafeArray<f32, 4> mMaxAngles{};
    /* 0x098 */ sead::SafeArray<f32, 4> mMinAngles{};
    /* 0x0a8 */ sead::SafeArray<sead::Vector3f, 4> mRayOffsets{};
    /* 0x0d8 */ sead::SafeArray<IkBoneChain, 4> mChains;
    /* 0x178 */ sead::SafeArray<sead::Vector3f, 4> mLocalOffsets{};
    /* 0x1a8 */ sead::SafeArray<sead::Vector3f, 4> mLocalNormals{};
    /* 0x1d8 */ sead::SafeArray<f32, 4> mHeightCorrections{};
    /* 0x1e8 */ gsys::Model* mModel = nullptr;
    /* 0x1f0 */ sead::BitFlag32 mFlags{};
    /* 0x1f4 */ f32 mWeight = 1.0f;
    /* 0x1f8 */ f32 mFrontRayLength = 0.5f;
    /* 0x1fc */ f32 mRearUpRayLength = 1.0f;
    /* 0x200 */ f32 mRearDownRayLength = 0.8f;
};
KSYS_CHECK_SIZE_NX150(HorseLegIk, 0x208);

}  // namespace uking::act
