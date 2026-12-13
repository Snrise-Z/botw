#pragma once

#include "Game/Actor/actAITreeVariableBase.h"

namespace uking {

/// AI tree variable that keeps track of the grudge marks left on the four-footed beast.
class GanonBeastGrudgeMarkMgr : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(GanonBeastGrudgeMarkMgr, AITreeVariableBase)
public:
    ~GanonBeastGrudgeMarkMgr() override = default;
};
KSYS_CHECK_SIZE_NX150(GanonBeastGrudgeMarkMgr, 0x8);

}  // namespace uking
