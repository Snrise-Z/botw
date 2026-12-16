#pragma once

#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Cooking/cookManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// AI tree variable that holds the result of the most recent cooking attempt.
class CurrentCookResultHolder : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(CurrentCookResultHolder, AITreeVariableBase)
public:
    ~CurrentCookResultHolder() override = default;

    /* 0x08 */ CookItem mCookItem;
};
KSYS_CHECK_SIZE_NX150(CurrentCookResultHolder, 0x230);

}  // namespace uking
