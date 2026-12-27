#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// AI tree variable that stores the movement parameters shared by a Lynel's AI actions.
class LynelMoveParam : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(LynelMoveParam, AITreeVariableBase)

public:
    ~LynelMoveParam() override;

    const f32* mStartRotBoostAngle{};
    const f32* mMaxRotBoostAngle{};
    const f32* mRotBoostScale{};
    const f32* mRotBoostScaleGearTop{};
    const f32* mMoveStraightAngle{};
    const f32* mFrontCheckStartOffset{};
    const f32* mFrontCheckDist{};
    const f32* mSideCheckAngle{};
    const f32* mFrontCheckNavRadius{};
};
KSYS_CHECK_SIZE_NX150(LynelMoveParam, 0x50);

}  // namespace uking::act
