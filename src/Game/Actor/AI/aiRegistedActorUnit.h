#pragma once

#include "Game/Actor/System/actRegistedActorSet.h"
#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// The "RegistedActorUnit" AI tree variable: the set of actors that have registered
/// themselves with an AI.
class RegistedActorUnit : public uking::AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(RegistedActorUnit, uking::AITreeVariableBase)
public:
    ~RegistedActorUnit() override = default;

    /* 0x08 */ uking::act::RegistedActorSet mRegistedActorSet;
};
KSYS_CHECK_SIZE_NX150(RegistedActorUnit, 0x3e8);

}  // namespace uking::ai
