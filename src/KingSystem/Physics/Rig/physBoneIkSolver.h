#pragma once

#include <gsys/gsysModelAccessKey.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// Applies the height correction shared by the two legs to a single bone.
class BoneIkSolver {
public:
    virtual ~BoneIkSolver();
    static void destroy(BoneIkSolver* solver);
    void resetHeightOffset();

private:
    BoneIkSolver() = default;

    /* 0x08 */ gsys::Model* mModel = nullptr;
    /* 0x10 */ s32 mBoneIndex = -1;
    /* 0x18 */ gsys::BoneAccessKeyEx mBoneKey;
    /* 0x50 */ f32 mHeightOffset = 0.0f;
    /* 0x54 */ f32 mWeight = 1.0f;
    /* 0x58 */ f32 mMaxHeightOffset = 0.0f;
    /* 0x5c */ f32 mLoweringThreshold = 0.0f;
};
KSYS_CHECK_SIZE_NX150(BoneIkSolver, 0x60);

}  // namespace ksys::phys
