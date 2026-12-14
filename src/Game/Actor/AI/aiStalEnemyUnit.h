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

    /// Bits of the flag byte shared between the Stal enemy's actions.
    enum class Flag : u8 {
        /// Set to ask the Stal enemy to reboot (regrow its head).
        Reboot = 0x40,
    };

    // 0x08
    u8 mFlags{};
};

namespace act {

StalEnemyUnit* getStalEnemyUnitAITreeVar_0(ksys::act::Actor* actor);

}  // namespace act

}  // namespace uking
