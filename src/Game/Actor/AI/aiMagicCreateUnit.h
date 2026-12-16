#pragma once

#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// AI tree variable that owns the actors created by the magic rods and the Master Sword's
/// projectile magic.
class MagicCreateUnit : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(MagicCreateUnit, AITreeVariableBase)
public:
    ~MagicCreateUnit() override;

    /// The handles of the actors this unit created. They are released in the destructor.
    ksys::act::BaseProcHandle mHandles[9];  // 0x08
};
KSYS_CHECK_SIZE_NX150(MagicCreateUnit, 0x98);

}  // namespace uking
