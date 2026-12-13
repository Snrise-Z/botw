#pragma once

#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// The "SiteBossSwordAfterImageUnit" AI tree variable: shares the state of the
/// sword after-images of the boss with the actions that manage them.
class SiteBossSwordAfterImageUnit : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(SiteBossSwordAfterImageUnit, AITreeVariableBase)
public:
    ~SiteBossSwordAfterImageUnit() override = default;

    // 0x08
    bool mIsElecSword{};
    // 0x09
    bool mIsElecShield{};
};
KSYS_CHECK_SIZE_NX150(SiteBossSwordAfterImageUnit, 0x10);

}  // namespace uking
