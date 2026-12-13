#pragma once

#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// AI tree variable that carries the bind information for an event.
class EventBindUnit : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(EventBindUnit, AITreeVariableBase)
public:
    ~EventBindUnit() override;
};
KSYS_CHECK_SIZE_NX150(EventBindUnit, 0x8);

}  // namespace uking
