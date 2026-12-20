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

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed or derive from this one, like in the original. The translation unit that owns
// the vtable expands it out of line so the standalone complete-object destructor is still emitted.
#ifndef EVENT_BIND_UNIT_EMIT_OUT_OF_LINE_DTOR
inline EventBindUnit::~EventBindUnit() = default;
#endif

}  // namespace uking
