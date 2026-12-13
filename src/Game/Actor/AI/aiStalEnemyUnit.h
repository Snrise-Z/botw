#pragma once

#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking {

/// The "StalEnemyUnit" AI tree variable: the shared state of a Stal enemy (and its parts).
class StalEnemyUnit : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(StalEnemyUnit, AITreeVariableBase)
public:
    ~StalEnemyUnit() override = default;

    // 0x08: flags shared between the Stal enemy's actions; bit 6 marks a reboot request.
    u8 mFlags{};
};

namespace act {

StalEnemyUnit* getStalEnemyUnitAITreeVar_0(ksys::act::Actor* actor);

}  // namespace act

}  // namespace uking
