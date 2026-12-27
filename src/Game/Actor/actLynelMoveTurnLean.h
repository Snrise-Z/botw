#pragma once

#include <math/seadVector.h>
#include "Game/Actor/actLynelMoveParam.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
namespace ai {
class ActionBase;
}
}  // namespace ksys::act

namespace uking::act {

/// Controls a Lynel's turn direction and lean animation while following a path.
class LynelMoveTurnLean {
public:
    LynelMoveTurnLean();   // 0x710070f974
    ~LynelMoveTurnLean();  // 0x710070f980

    void loadParams(const ksys::act::ai::ActionBase* action);                       // 0x710070f984
    void reset(ksys::act::Actor* actor);                                            // 0x710070f9cc
    void update(ksys::act::Actor* actor, const sead::Vector3f& dir, f32 distance);  // 0x710070fa84

private:
    s32 mTurnDirection;
    LynelMoveParam* mMoveParam;
    /// Shared tree variable slot returned by getAITreeVariable<void> for "LynelMoveParam".
    void* mMoveParamSlot;
};
KSYS_CHECK_SIZE_NX150(LynelMoveTurnLean, 0x18);

}  // namespace uking::act
