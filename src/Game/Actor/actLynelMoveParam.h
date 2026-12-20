#pragma once

#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// AI tree variable that stores the movement parameters shared by a Lynel's AI actions.
class LynelMoveParam : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(LynelMoveParam, AITreeVariableBase)

public:
    ~LynelMoveParam() override;
};
KSYS_CHECK_SIZE_NX150(LynelMoveParam, 0x8);

}  // namespace uking::act
