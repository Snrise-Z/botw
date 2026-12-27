#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
}

namespace ksys::phys {
class BoneChain;
}

namespace uking::act {

/// Distributes a height correction between the last two joints before the tip.
class GolemFootIkSolver {
public:
    static void destroy(GolemFootIkSolver* solver);

private:
    friend class GolemFootIk;
    GolemFootIkSolver() = default;
    const sead::SafeString& getTipBoneName() const;

    /* 0x00 */ gsys::Model* mModel = nullptr;
    /* 0x08 */ ksys::phys::BoneChain* mChain = nullptr;
    /* 0x10 */ s32 mFirstJoint = 0;
    /* 0x14 */ s32 mSecondJoint = 0;
    /* 0x18 */ s32 mTip = 0;
    /* 0x1c */ f32 mFirstUpLimit = 30.0f;
    /* 0x20 */ f32 mFirstDownLimit = 30.0f;
    /* 0x24 */ f32 mSecondUpLimit = 30.0f;
    /* 0x28 */ f32 mSecondDownLimit = 30.0f;
    /* 0x2c */ f32 mWeight = 1.0f;
    /* 0x30 */ f32 mLowerRate = 1.0f;
    /* 0x34 */ f32 mRaiseRate = 1.0f;
    /* 0x38 */ f32 mFirstOffset = 0.0f;
    /* 0x3c */ f32 mSecondOffset = 0.0f;
};
KSYS_CHECK_SIZE_NX150(GolemFootIkSolver, 0x40);

}  // namespace uking::act
