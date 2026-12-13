#pragma once

#include "Game/Actor/AI/behaviorSetDefenselessDCCallback.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SetDefenselessInAirDCCallback : public SetDefenselessDCCallback {
    SEAD_RTTI_OVERRIDE(SetDefenselessInAirDCCallback, SetDefenselessDCCallback)
public:
    explicit SetDefenselessInAirDCCallback(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
};
KSYS_CHECK_SIZE_NX150(SetDefenselessInAirDCCallback, 0x58);

}  // namespace uking::behavior
