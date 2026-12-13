#pragma once

#include "Game/Actor/AI/behaviorSetDefenselessDCCallback.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SetDefenselessInAirDCCallback : public SetDefenselessDCCallback {
    SEAD_RTTI_OVERRIDE(SetDefenselessInAirDCCallback, SetDefenselessDCCallback)
public:
    explicit SetDefenselessInAirDCCallback(const InitArg& arg);

    void calc() override;
};
KSYS_CHECK_SIZE_NX150(SetDefenselessInAirDCCallback, 0x58);

}  // namespace uking::behavior
