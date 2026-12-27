#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// A reference to an actor that was spawned by another actor's AI.
class ActorLink : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(ActorLink, AITreeVariableBase)
public:
    ActorLink() = default;
    ~ActorLink() override = default;

    bool hasProc() const { return mProcLink.hasProc(); }

    // 0x8
    ksys::act::BaseProcLink mProcLink;
};
KSYS_CHECK_SIZE_NX150(ActorLink, 0x18);

}  // namespace uking
