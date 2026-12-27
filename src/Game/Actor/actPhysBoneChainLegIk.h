#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMathCalcCommon.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class BoneChain;
}

namespace sead {
class Heap;
}

namespace uking::act {

/// Blends a correction on the common parent of the two leg bones.
class PhysBoneChainLegIk {
public:
    struct InitArg;
    static PhysBoneChainLegIk* create(sead::Heap* heap, const InitArg& arg);
    virtual ~PhysBoneChainLegIk();

    void stepWeightTowardTarget(bool enabled);

private:
    PhysBoneChainLegIk() = default;
    bool init(sead::Heap* heap, const InitArg& arg);

    /* 0x08 */ f32 mMaxAngle = sead::Mathf::pi2();
    /* 0x10 */ ksys::phys::BoneChain* mBoneChain = nullptr;
    /* 0x18 */ gsys::BoneAccessKeyEx mLeftLeg;
    /* 0x50 */ gsys::BoneAccessKeyEx mRightLeg;
    /* 0x88 */ bool mCompensateLegTransforms = true;
    /* 0x8c */ f32 mWeight = 0.0f;
    /* 0x90 */ f32 mTargetWeight = 0.5f;
    /* 0x94 */ f32 mEnableRate = 0.2f;
    /* 0x98 */ f32 mDisableRate = 0.1f;
};
KSYS_CHECK_SIZE_NX150(PhysBoneChainLegIk, 0xa0);

}  // namespace uking::act
