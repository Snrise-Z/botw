#pragma once

#include "Game/Actor/AI/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actAcceptLSwordDamageCallback.h"

namespace uking::behavior {

class AcceptLSwordDamageDCCallback : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(AcceptLSwordDamageDCCallback, SetDamageCallback)
public:
    explicit AcceptLSwordDamageDCCallback(const InitArg& arg);
    ~AcceptLSwordDamageDCCallback() override;

protected:
    ksys::act::DamageCallback* getDamageCallback() override;

private:
    act::AcceptLSwordDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(AcceptLSwordDamageDCCallback, 0x58);

}  // namespace uking::behavior
