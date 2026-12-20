#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// AI tree variable that shares a model bind info between the actor and binding actions.
class EventBindUnit : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(EventBindUnit, AITreeVariableBase)
public:
    ~EventBindUnit() override;

    /* 0x08 */ ksys::act::ModelBindInfo* mModelBindInfo{};
};
KSYS_CHECK_SIZE_NX150(EventBindUnit, 0x10);

inline EventBindUnit::~EventBindUnit() = default;

}  // namespace uking
