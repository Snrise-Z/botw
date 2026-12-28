#pragma once

#include "Game/Actor/AI/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actDefenselessDamageCallback.h"

namespace uking::behavior {

class SetDefenselessDCCallback : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetDefenselessDCCallback, SetDamageCallback)
public:
    explicit SetDefenselessDCCallback(const InitArg& arg);
    ~SetDefenselessDCCallback() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    ksys::act::DamageCallback* getDamageCallback() override;

private:
    act::DefenselessDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetDefenselessDCCallback, 0x58);

}  // namespace uking::behavior
