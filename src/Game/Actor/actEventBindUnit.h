#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking {

/// AI tree variable that shares a model bind info between the actor and binding actions.
class EventBindUnit : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(EventBindUnit, AITreeVariableBase)
public:
    /* 0x08 */ ksys::act::ModelBindInfo* mModelBindInfo{};
};

}  // namespace uking
